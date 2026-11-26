#include <cstddef>
#include <cstdint>

extern "C" {
extern uint32_t _estack;
extern uint32_t _sstack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

using InitFunc = void (*)();
extern InitFunc __preinit_array_start[];
extern InitFunc __preinit_array_end[];
extern InitFunc __init_array_start[];
extern InitFunc __init_array_end[];

[[noreturn]] void Reset_Handler();
void Default_Handler();
void kernel_main();
}

#define WEAK_DEFAULT __attribute__((weak, alias("Default_Handler")))

extern "C" {
WEAK_DEFAULT void NMI_Handler();
WEAK_DEFAULT void HardFault_Handler();
WEAK_DEFAULT void MemManage_Handler();
WEAK_DEFAULT void BusFault_Handler();
WEAK_DEFAULT void UsageFault_Handler();
WEAK_DEFAULT void SecureFault_Handler();
WEAK_DEFAULT void SVC_Handler();
WEAK_DEFAULT void DebugMon_Handler();
WEAK_DEFAULT void PendSV_Handler();
WEAK_DEFAULT void SysTick_Handler();
}

using VectorEntry = void (*)();

extern "C" __attribute__((section(".vectors"), used))
const VectorEntry vector_table[68]{reinterpret_cast<VectorEntry>(&_estack),
                                   Reset_Handler,
                                   NMI_Handler,
                                   HardFault_Handler,
                                   MemManage_Handler,
                                   BusFault_Handler,
                                   UsageFault_Handler,
                                   SecureFault_Handler,
                                   nullptr,
                                   nullptr,
                                   nullptr,
                                   SVC_Handler,
                                   DebugMon_Handler,
                                   nullptr,
                                   PendSV_Handler,
                                   SysTick_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler,
                                   Default_Handler};

extern "C" __attribute__((section(".picobin_block"), used))
const uint32_t picobin_image_def[]{0xffffded3, // PICOBIN Block marker start
                                   0x10210142, 0x000001ff, 0x00000000,
                                   0xab123579};

extern "C" [[noreturn]] void Reset_Handler() {
  asm volatile("msr msplim, %0" ::"r"(&_sstack) : "memory");
  volatile uint32_t *const VTOR =
      reinterpret_cast<volatile uint32_t *>(0xE000ED08);
  volatile uint32_t *const CPACR =
      reinterpret_cast<volatile uint32_t *>(0xE000ED88);
  *CPACR |= (0xFu << 20);
  asm volatile("dsb \n isb" ::: "memory");

  uint32_t *src = &_sidata;
  uint32_t *dst = &_sdata;
  while (dst < &_edata) {
    *dst++ = *src++;
  }

  for (uint32_t *bss = &_sbss; bss < &_ebss; ++bss) {
    *bss = 0;
  }

  for (InitFunc *fn = __preinit_array_start; fn < __preinit_array_end; ++fn) {
    (*fn)();
  }

  for (InitFunc *fn = __init_array_start; fn < __init_array_end; ++fn) {
    (*fn)();
  }

  kernel_main();

  while (true) {
    asm volatile("wfi");
  }
}

extern "C" void Default_Handler() {
  while (true) {
    asm volatile("bkpt #0");
  }
}
