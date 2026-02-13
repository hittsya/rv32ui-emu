# riscv32ui emulator

Simple emulator for `RV32I` instruction set. That is just me researching riscv

## Dependencies
* `riscv32-unknown-elf` toolchain
* Some C++ compiler
* Cmake >=  3.30.0

## Build
### Build tests
```
# Build tests
cd riscv-tests
git submodule update --init --recursive
autoconf
./configure
make
make install
cd ..
```


### Build app
```
mkdir -p build && cd build
cmake ..
make
```

### Execute
Then u can execute

```
./build/riscv_emu
```

And see such logs

```
...
[2026-02-13 13:16:13.101] [trace] 	PC=0x00000668 INS=0x0ff0000f OPCODE=MISC_MEM rd=0 rs1=0 rs2=31 f3=0x0 f7=0x07 imm_i=255
[2026-02-13 13:16:13.101] [trace] 	PC=0x0000066c INS=0x00100193 OPCODE=OP_IMM rd=3 rs1=0 rs2=1 f3=0x0 f7=0x00 imm_i=1
[2026-02-13 13:16:13.101] [trace] 	PC=0x00000670 INS=0x05d00893 OPCODE=OP_IMM rd=17 rs1=0 rs2=29 f3=0x0 f7=0x02 imm_i=93
[2026-02-13 13:16:13.101] [trace] 	PC=0x00000674 INS=0x00000513 OPCODE=OP_IMM rd=10 rs1=0 rs2=0 f3=0x0 f7=0x00 imm_i=0
[2026-02-13 13:16:13.101] [trace] 	PC=0x00000678 INS=0x00000073 OPCODE=SYSTEM rd=0 rs1=0 rs2=0 f3=0x0 f7=0x00 imm_i=0
[2026-02-13 13:16:13.101] [info] PASS
[2026-02-13 13:16:13.101] [info] Loading test: riscv-tests/isa/rv32ui-p-xori
[2026-02-13 13:16:13.101] [info] Found 'tohost' at 0x80001000
[2026-02-13 13:16:13.101] [info] ELF loaded successfully. Entry = 0x80000000
[2026-02-13 13:16:13.101] [trace] 	PC=0x00000000 INS=0x0500006f OPCODE=JAL rd=0 rs1=0 rs2=16 f3=0x0 f7=0x02 imm_i=80
[2026-02-13 13:16:13.101] [trace] 	PC=0x00000050 INS=0x00000093 OPCODE=OP_IMM rd=1 rs1=0 rs2=0 f3=0x0 f7=0x00 imm_i=0
[2026-02-13 13:16:13.101] [trace] 	PC=0x00000054 INS=0x00000113 OPCODE=OP_IMM rd=2 rs1=0 rs2=0 f3=0x0 f7=0x00 imm_i=0
...
```
