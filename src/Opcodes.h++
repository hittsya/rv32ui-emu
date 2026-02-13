#pragma once
#include <string_view>

enum class Opcode : uint32_t
{
  LOAD = 0x03,
  LOAD_FP = 0x07,
  MISC_MEM = 0x0F,
  OP_IMM = 0x13,
  AUIPC = 0x17,
  OP_IMM_32 = 0x1B,

  STORE = 0x23,
  STORE_FP = 0x27,
  AMO = 0x2F,

  OP = 0x33,
  LUI = 0x37,
  OP_32 = 0x3B,

  BRANCH = 0x63,
  JALR = 0x67,
  JAL = 0x6F,
  SYSTEM = 0x73,
};

constexpr std::string_view
op_2_str(Opcode op)
{
  switch (op) {
    case Opcode::LOAD:
      return "LOAD";
    case Opcode::LOAD_FP:
      return "LOAD_FP";
    case Opcode::MISC_MEM:
      return "MISC_MEM";
    case Opcode::OP_IMM:
      return "OP_IMM";
    case Opcode::AUIPC:
      return "AUIPC";
    case Opcode::OP_IMM_32:
      return "OP_IMM_32";

    case Opcode::STORE:
      return "STORE";
    case Opcode::STORE_FP:
      return "STORE_FP";
    case Opcode::AMO:
      return "AMO";

    case Opcode::OP:
      return "OP";
    case Opcode::LUI:
      return "LUI";
    case Opcode::OP_32:
      return "OP_32";

    case Opcode::BRANCH:
      return "BRANCH";
    case Opcode::JALR:
      return "JALR";
    case Opcode::JAL:
      return "JAL";
    case Opcode::SYSTEM:
      return "SYSTEM";
  }

  return "UNKNOWN";
}
