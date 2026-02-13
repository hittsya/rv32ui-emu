#pragma once

#include "Memory.h++"
#include <cstdint>
#include <memory>

namespace rv32ui {

class CPU
{
public:
  bool step();

private:
  int32_t signExtend(uint32_t val, int bits);
  int32_t decodeBranchImm(uint32_t ins);
  int32_t decodeJalImm(uint32_t ins);

public:
  uint32_t regs[32]{};
  uint32_t csr[4096]{};
  uint32_t pc = 0;
  uint32_t tohost_addr = 0xffffffff;
  std::shared_ptr<Memory> mem;
};

}
