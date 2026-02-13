#include "CPU.h++"
#include "Opcodes.h++"
#include <format>
#include <spdlog/spdlog.h>

bool
rv32ui::CPU::step()
{
  uint32_t ins = mem->load32(pc);
  Opcode opcode = static_cast<Opcode>(ins & 0x7f);
  uint32_t rd = (ins >> 7) & 0x1f;
  uint32_t funct3 = (ins >> 12) & 7;
  uint32_t rs1 = (ins >> 15) & 0x1f;
  uint32_t rs2 = (ins >> 20) & 0x1f;
  uint32_t funct7 = ins >> 25;

  int32_t imm_i = signExtend(ins >> 20, 12);
  int32_t imm_s = signExtend(((ins >> 25) << 5) | ((ins >> 7) & 0x1f), 12);
  int32_t imm_u = ins & 0xfffff000;

  regs[0] = 0;

  spdlog::trace("\tPC=0x{:08x} INS=0x{:08x} OPCODE={} rd={} rs1={} rs2={} "
                "f3=0x{:x} f7=0x{:02x} imm_i={}",
                pc,
                ins,
                op_2_str(opcode),
                rd,
                rs1,
                rs2,
                funct3,
                funct7,
                imm_i);

  switch (opcode) {
    case Opcode::OP: {
      switch (funct3) {
        case 0x0:
          regs[rd] =
            (funct7 == 0x20) ? regs[rs1] - regs[rs2] : regs[rs1] + regs[rs2];
          break;
        case 0x1:
          regs[rd] = regs[rs1] << (regs[rs2] & 0x1f);
          break;
        case 0x2:
          regs[rd] = (int32_t)regs[rs1] < (int32_t)regs[rs2];
          break;
        case 0x3:
          regs[rd] = regs[rs1] < regs[rs2];
          break;
        case 0x4:
          regs[rd] = regs[rs1] ^ regs[rs2];
          break;
        case 0x5:
          regs[rd] = (funct7 == 0x20)
                       ? ((int32_t)regs[rs1] >> (regs[rs2] & 0x1f))
                       : (regs[rs1] >> (regs[rs2] & 0x1f));
          break;
        case 0x6:
          regs[rd] = regs[rs1] | regs[rs2];
          break;
        case 0x7:
          regs[rd] = regs[rs1] & regs[rs2];
          break;
      }

      pc += 4;
      break;
    }

    case Opcode::OP_IMM: {
      switch (funct3) {
        case 0x0:
          regs[rd] = regs[rs1] + imm_i;
          break;
        case 0x2:
          regs[rd] = (int32_t)regs[rs1] < imm_i;
          break;
        case 0x3:
          regs[rd] = regs[rs1] < (uint32_t)imm_i;
          break;
        case 0x4:
          regs[rd] = regs[rs1] ^ imm_i;
          break;
        case 0x6:
          regs[rd] = regs[rs1] | imm_i;
          break;
        case 0x7:
          regs[rd] = regs[rs1] & imm_i;
          break;
        case 0x1:
          regs[rd] = regs[rs1] << (imm_i & 0x1f);
          break;
        case 0x5:
          regs[rd] = (funct7 == 0x20) ? ((int32_t)regs[rs1] >> (imm_i & 0x1f))
                                      : (regs[rs1] >> (imm_i & 0x1f));
          break;
      }

      pc += 4;
      break;
    }

    case Opcode::LOAD: {
      uint32_t addr = regs[rs1] + imm_i;

      switch (funct3) {
        case 0x0:
          regs[rd] = signExtend(mem->load8(addr), 8);
          break;
        case 0x1:
          regs[rd] = signExtend(mem->load16(addr), 16);
          break;
        case 0x2:
          regs[rd] = mem->load32(addr);
          break;
        case 0x4:
          regs[rd] = mem->load8(addr);
          break;
        case 0x5:
          regs[rd] = mem->load16(addr);
          break;
      }

      pc += 4;
      break;
    }

    case Opcode::STORE: {
      uint32_t addr = regs[rs1] + imm_s;

      if (addr == tohost_addr) {
        if (regs[rs2] == 1) {
          spdlog::info("PASS");
          return false;
        } else {
          spdlog::info("FAIL: " + std::to_string(regs[rs2]));
          return false;
        }
      }

      switch (funct3) {
        case 0x0:
          mem->store8(addr, regs[rs2]);
          break;
        case 0x1:
          mem->store16(addr, regs[rs2]);
          break;
        case 0x2:
          mem->store32(addr, regs[rs2]);
          break;
      }

      pc += 4;
      break;
    }

    case Opcode::BRANCH: {
      int32_t off = decodeBranchImm(ins);
      bool take = false;

      switch (funct3) {
        case 0x0:
          take = regs[rs1] == regs[rs2];
          break;
        case 0x1:
          take = regs[rs1] != regs[rs2];
          break;
        case 0x4:
          take = (int32_t)regs[rs1] < (int32_t)regs[rs2];
          break;
        case 0x5:
          take = (int32_t)regs[rs1] >= (int32_t)regs[rs2];
          break;
        case 0x6:
          take = regs[rs1] < regs[rs2];
          break;
        case 0x7:
          take = regs[rs1] >= regs[rs2];
          break;
      }

      pc = take ? pc + off : pc + 4;
      break;
    }

    case Opcode::JAL: {
      int32_t off = decodeJalImm(ins);
      regs[rd] = pc + 4;
      pc += off;
      break;
    }

    case Opcode::JALR: {
      uint32_t t = pc + 4;
      pc = (regs[rs1] + imm_i) & ~1;
      regs[rd] = t;
      break;
    }

    case Opcode::LUI: {
      regs[rd] = imm_u;
      pc += 4;
      break;
    } break;

    case Opcode::AUIPC: {
      regs[rd] = pc + imm_u;
      pc += 4;
    } break;

    case Opcode::SYSTEM: {
      uint32_t csr_addr = ins >> 20;

      switch (funct3) {
        case 0x0: {                // ECALL / EBREAK / MRET
          if (ins == 0x00000073) { // ECALL
            uint32_t code = regs[10];

            if (code == 0) {
              spdlog::info("PASS");
              return false;
            } else {
              spdlog::error("FAIL " + std::to_string(code));
              return false;
            }
          }

          if (ins == 0x30200073) { // MRET
            pc = csr[0x341];
            break;
          }

          spdlog::error("Unknown SYSTEM 0x73");
          return false;
        }

        case 0x1: { // CSRRW
          uint32_t old = csr[csr_addr];
          csr[csr_addr] = regs[rs1];
          regs[rd] = old;
          pc += 4;
          break;
        }

        case 0x2: { // CSRRS
          uint32_t old = csr[csr_addr];
          csr[csr_addr] |= regs[rs1];
          regs[rd] = old;
          pc += 4;
          break;
        }

        case 0x3: { // CSRRC
          uint32_t old = csr[csr_addr];
          csr[csr_addr] &= ~regs[rs1];
          regs[rd] = old;
          pc += 4;
          break;
        }

        case 0x5: { // CSRRWI
          uint32_t old = csr[csr_addr];
          csr[csr_addr] = rs1;
          regs[rd] = old;
          pc += 4;
          break;
        }

        case 0x6: { // CSRRSI
          uint32_t old = csr[csr_addr];
          csr[csr_addr] |= rs1;
          regs[rd] = old;
          pc += 4;
          break;
        }

        case 0x7: { // CSRRCI
          uint32_t old = csr[csr_addr];
          csr[csr_addr] &= ~rs1;
          regs[rd] = old;
          pc += 4;
          break;
        }

        default:
          spdlog::error("Unhandled CSR funct3");
          return false;
      }

      break;
    }

    case Opcode::MISC_MEM: {
      pc += 4;
    } break;

    default: {
      spdlog::error("Unknown opcode: + " + std::to_string((uint32_t)opcode));
      return false;
    }
  }

  return true;
}

int32_t
rv32ui::CPU::signExtend(uint32_t val, int bits)
{
  uint32_t m = 1u << (bits - 1);
  return (val ^ m) - m;
}

int32_t
rv32ui::CPU::decodeBranchImm(uint32_t ins)
{
  uint32_t imm = ((ins >> 31) << 12) | (((ins >> 7) & 1) << 11) |
                 (((ins >> 25) & 0x3f) << 5) | (((ins >> 8) & 0xf) << 1);

  return signExtend(imm, 13);
}

int32_t
rv32ui::CPU::decodeJalImm(uint32_t ins)
{
  uint32_t imm = ((ins >> 31) << 20) | (((ins >> 12) & 0xff) << 12) |
                 (((ins >> 20) & 1) << 11) | (((ins >> 21) & 0x3ff) << 1);

  return signExtend(imm, 21);
}
