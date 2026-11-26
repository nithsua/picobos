#include <cstddef>
#include <cstdint>
#include <new>

extern "C" {
extern uint8_t _sheap;
extern uint8_t _eheap;

void *__dso_handle = nullptr;

int __cxa_atexit(void (*)(void *), void *, void *) { return 0; }

void __cxa_pure_virtual() {
  while (true) {
    asm volatile("bkpt #1");
  }
}
}

namespace {
uintptr_t heap_cursor = 0;

void *early_kmalloc(size_t size, size_t align = 8) {
  if (heap_cursor == 0) {
    heap_cursor = reinterpret_cast<uintptr_t>(&_sheap);
  }
  uintptr_t aligned = (heap_cursor + (align - 1)) & ~(align - 1);
  uintptr_t next = aligned + size;
  if (next > reinterpret_cast<uintptr_t>(&_eheap)) {
    return nullptr;
  }

  heap_cursor = next;
  return reinterpret_cast<void *>(aligned);
}
} // namespace

void *operator new(size_t size) { return early_kmalloc(size); }

void *operator new[](size_t size) { return early_kmalloc(size); }

void *operator new(size_t size, std::align_val_t align) {
  return early_kmalloc(size, static_cast<size_t>(align));
}

void *operator new[](size_t size, std::align_val_t align) {
  return early_kmalloc(size, static_cast<size_t>(align));
}

void operator delete(void *) noexcept {}
void operator delete(void *, size_t) noexcept {}
void operator delete(void *, std::align_val_t) noexcept {}
void operator delete[](void *) noexcept {}
void operator delete[](void *, size_t) noexcept {}
void operator delete[](void *, std::align_val_t) noexcept {}
