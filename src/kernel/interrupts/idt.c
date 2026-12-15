#include <stdint.h>

#include "idt.h"
#include "cpu.h"

#define IDT_SIZE 256

static idt_entry idt[IDT_SIZE] = {0};
static pseudo_descriptor descriptor;

static void set_idt_gate(const uint8_t id, const uint32_t offset)
{
  idt[id] = (idt_entry) {
    .offset_low = offset & 0xFFFF,
    .selector = get_cs(),
    .zero = 0,
    .type_attr = 0b10001110,
    .offset_high = offset >> 16,
  };

  lidt(&descriptor);

  // only for debugging
  volatile uint8_t a = 1;
  volatile uint8_t b = 0;
  volatile uint8_t c = a/b;
}

void idt_init()
{
  descriptor = (pseudo_descriptor) {
    .limit = sizeof(idt) - 1,
    .base = (uint32_t) &idt,
  };

  for (int i = 0; i < IDT_SIZE; i++)
  {
    idt[i] = (idt_entry) {};
  }

  set_idt_gate(0, 0x11223344);
}
