#include "VirtualMachine.h++"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <spdlog/spdlog.h>

rv32ui::VirtualMachine::VirtualMachine()
{
  spdlog::set_level(spdlog::level::trace);

  m_cpu = std::make_unique<CPU>();
  m_memory = std::make_shared<Memory>();
}

rv32ui::VirtualMachine::~VirtualMachine()
{
  spdlog::shutdown();
}

void
rv32ui::VirtualMachine::run()
{
  while (true) {
    if (!m_cpu->step()) {
      break;
    }
  }
}

std::vector<std::string>
rv32ui::VirtualMachine::findRV32UITests() const
{
  std::vector<std::string> tests;

  std::filesystem::path isaPath = "riscv-tests/isa";
  if (!std::filesystem::exists(isaPath) ||
      !std::filesystem::is_directory(isaPath)) {
    return tests;
  }

  for (const auto& entry : std::filesystem::directory_iterator(isaPath)) {
    if (!entry.is_regular_file()) {
      continue;
    }

    std::string filename = entry.path().filename().string();

    if (filename.rfind("rv32ui-p-", 0) == 0 &&
        entry.path().extension() != ".dump") {
      tests.push_back(entry.path().string());
    }
  }

  std::sort(tests.begin(), tests.end());
  return tests;
}

bool
rv32ui::VirtualMachine::loadELF(std::string const& elf)
{
  spdlog::info("Loading test: " + elf);

  std::ifstream f(elf, std::ios::binary);
  if (!f) {
    spdlog::error("Failed loading test: " + elf);
    return false;
  }

  Elf32_Ehdr eh;
  if (!f.read(reinterpret_cast<char*>(&eh), sizeof(eh))) {
    spdlog::error("Failed reading ELF header");
    return false;
  }

  if (memcmp(eh.e_ident, ELFMAG, SELFMAG) != 0) {
    spdlog::error("Invalid ELF magic");
    return false;
  }

  if (eh.e_ident[EI_CLASS] != ELFCLASS32) {
    spdlog::error("Not a 32-bit ELF");
    return false;
  }

  if (eh.e_machine != EM_RISCV) {
    spdlog::error("Not a RISC-V ELF");
    return false;
  }

  f.seekg(eh.e_phoff);

  std::vector<Elf32_Phdr> phdrs(eh.e_phnum);
  if (!f.read(reinterpret_cast<char*>(phdrs.data()),
              eh.e_phnum * sizeof(Elf32_Phdr))) {
    spdlog::error("Failed reading program headers");
    return false;
  }

  static constexpr uint32_t RAM_BASE = 0x80000000;

  for (const auto& ph : phdrs) {
    if (ph.p_type != PT_LOAD)
      continue;

    if (ph.p_paddr < RAM_BASE) {
      spdlog::error("Invalid physical address in ELF");
      return false;
    }

    uint32_t load_addr = ph.p_paddr - RAM_BASE;

    if (load_addr + ph.p_filesz > m_memory->total()) {
      spdlog::error("ELF segment exceeds RAM size");
      return false;
    }

    f.seekg(ph.p_offset);

    if (!f.read(reinterpret_cast<char*>(&m_memory->m_mem[load_addr]),
                ph.p_filesz)) {
      spdlog::error("Failed reading segment data");
      return false;
    }

    if (ph.p_memsz > ph.p_filesz) {
      memset(
        &m_memory->m_mem[load_addr + ph.p_filesz], 0, ph.p_memsz - ph.p_filesz);
    }
  }

  if (eh.e_entry < RAM_BASE) {
    spdlog::error("Invalid entry point");
    return false;
  }

  m_cpu->pc = eh.e_entry - RAM_BASE;
  m_cpu->mem = m_memory;

  if (!findToHost(f, eh)) {
    spdlog::warn("ELF loaded but 'tohost' not found");
  }

  spdlog::info("ELF loaded successfully. Entry = 0x{:08x}", m_cpu->pc + RAM_BASE);
  return true;
}

bool
rv32ui::VirtualMachine::findToHost(std::ifstream& f, Elf32_Ehdr const& eh)
{
  if (eh.e_shoff == 0 || eh.e_shnum == 0) {
    return false;
  }

  f.seekg(eh.e_shoff);
  std::vector<Elf32_Shdr> sh(eh.e_shnum);
  if (!f.read(reinterpret_cast<char*>(sh.data()),
              eh.e_shnum * sizeof(Elf32_Shdr))) {
    spdlog::error("Failed reading section headers");
    return false;
  }

  for (size_t i = 0; i < sh.size(); ++i) {
    if (sh[i].sh_type != SHT_SYMTAB) {
      continue;
    }

    const Elf32_Shdr& symtab = sh[i];
    if (symtab.sh_link >= sh.size()) {
      spdlog::error("Invalid string table link in symtab");
      return false;
    }

    const Elf32_Shdr& strtab = sh[symtab.sh_link];
    std::vector<char> str(strtab.sh_size);

    f.seekg(strtab.sh_offset);
    if (!f.read(str.data(), strtab.sh_size)) {
      spdlog::error("Failed reading string table");
      return false;
    }

    size_t count = symtab.sh_size / sizeof(Elf32_Sym);
    f.seekg(symtab.sh_offset);

    for (size_t s = 0; s < count; ++s) {

      Elf32_Sym sym{};
      if (!f.read(reinterpret_cast<char*>(&sym), sizeof(sym))) {
        spdlog::error("Failed reading symbol");
        return false;
      }

      if (sym.st_name >= str.size()) {
        continue;
      }

      const char* name = &str[sym.st_name];
      if (std::strcmp(name, "tohost") == 0) {
        m_cpu->tohost_addr = sym.st_value;
        spdlog::info("Found 'tohost' at 0x{:08x}", sym.st_value);
        return true;
      }
    }
  }

  spdlog::warn("'tohost' symbol not found");
  return false;
}
