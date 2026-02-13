#pragma once

#include "CPU.h++"
#include "Memory.h++"

#include <elf.h>
#include <memory>
#include <string>

namespace rv32ui {

class VirtualMachine
{
public:
  VirtualMachine();
  ~VirtualMachine();
  bool loadELF(std::string const& elf);
  std::vector<std::string> findRV32UITests() const;
  void run();

private:
  bool findToHost(std::ifstream& f, Elf32_Ehdr const& eh);

private:
  std::unique_ptr<CPU> m_cpu;
  std::shared_ptr<Memory> m_memory;
};

}
