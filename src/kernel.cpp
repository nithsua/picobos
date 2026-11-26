#include <cstdint>

struct BootCheck {
  uint32_t magic;
  BootCheck() : magic(0xC0FFEE42) {}
};

static BootCheck boot_check;

extern "C" void kernel_main() {
  [[maybe_unused]] volatile uint32_t status =
      (boot_check.magic == 0xC0FFEE42) ? 1 : 0;

  while (true) {
    asm volatile("wfi");
  }
}
