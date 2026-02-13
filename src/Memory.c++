#include "Memory.h++"

static constexpr uint32_t MEM_SIZE = 64 * 1024 * 1024;

rv32ui::Memory::Memory()
  : m_mem(MEM_SIZE, 0)
{}

rv32ui::Memory::~Memory() {}

size_t
rv32ui::Memory::total() const
{
  return MEM_SIZE;
}

uint8_t
rv32ui::Memory::load8(uint32_t addr)
{
  return m_mem[addr];
}

uint16_t
rv32ui::Memory::load16(uint32_t addr)
{
  return m_mem[addr] | (m_mem[addr + 1] << 8);
}

uint32_t
rv32ui::Memory::load32(uint32_t addr)
{
  return m_mem[addr] | (m_mem[addr + 1] << 8) | (m_mem[addr + 2] << 16) |
         (m_mem[addr + 3] << 24);
}

void
rv32ui::Memory::store8(uint32_t addr, uint8_t val)
{
  m_mem[addr] = val;
}

void
rv32ui::Memory::store16(uint32_t addr, uint16_t val)
{
  m_mem[addr] = val & 0xff;
  m_mem[addr + 1] = (val >> 8);
}

void
rv32ui::Memory::store32(uint32_t addr, uint32_t val)
{
  m_mem[addr] = val & 0xff;
  m_mem[addr + 1] = (val >> 8);
  m_mem[addr + 2] = (val >> 16);
  m_mem[addr + 3] = (val >> 24);
}
