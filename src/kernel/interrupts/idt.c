#include <stdint.h>

#include "idt.h"

#include "terminal/terminal.h"

#define IDT_SIZE 256

static idt_entry idt[IDT_SIZE] = {0};
static idt_ptr descriptor = {
  .limit = sizeof(idt) - 1,
  .base = (uint32_t) &idt,
};

// TODO: move to another location: make it public and generic
static inline void lidt(idt_ptr *descriptor_ptr)
{
  asm volatile ("lidt %0" : : "m"(*descriptor_ptr));
}

void idt_init()
{
  for (int i = 0; i < IDT_SIZE; i++)
  {
    idt[i] = (idt_entry) {};
  }

  // only for debugging
  idt[0] = (idt_entry) {
    .offset_low = 1,
    .selector = 2,
    .zero = 3,
    .type_attr = 4,
    .offset_high = 5,
  };

  lidt(&descriptor);
}
