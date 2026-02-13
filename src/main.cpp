#include "VirtualMachine.h++"

int
main(int argc, char** argv)
{
  rv32ui::VirtualMachine vm;

  for (auto const& test : vm.findRV32UITests()) {
    if (!vm.loadELF(test)) {
      continue;
    }

    vm.run();
  }

  return 0;
}
