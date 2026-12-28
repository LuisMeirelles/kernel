#include <stdint.h>

#include "idt.h"

#include "cpu.h"
#include "pic/pic.h"

#define IDT_SIZE 256

extern const uintptr_t isr_stub_table[32];

static idt_entry idt[IDT_SIZE];
static pseudo_descriptor descriptor;

static constexpr uint8_t PIC_MASTER_OFFSET = 32;
static constexpr uint8_t PIC_SLAVE_OFFSET = PIC_MASTER_OFFSET + 8;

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
}

void idt_init()
{
  descriptor = (pseudo_descriptor) {
    .limit = sizeof(idt) - 1,
    .base = (uint32_t) &idt,
  };

  for (int i = 0; i < PIC_SLAVE_OFFSET + 8; i++)
  {
    set_idt_gate(i, isr_stub_table[i]);
  }

  pic_init(PIC_MASTER_OFFSET, PIC_SLAVE_OFFSET);
}
