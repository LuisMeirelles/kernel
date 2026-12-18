#include <stdint.h>

#include "idt.h"
#include "cpu.h"
#include "terminal/terminal.h"

#define IDT_SIZE 256

extern void isr0();

typedef struct
{
  struct
  {
    uint32_t edi;
    uint32_t esi;
    uint32_t ebp;
    uint32_t esp;
    uint32_t ebx;
    uint32_t edx;
    uint32_t ecx;
    uint32_t eax;
  } regs;

  struct
  {
    uint32_t vector;
    uint32_t error_code;
  } info;

  struct
  {
    uint32_t eip;
    uint32_t cs;
    uint32_t eflags;
  } iret;
} interrupt_frame;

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

  set_idt_gate(0, (uintptr_t) &isr0);

  // only for debugging
  volatile uint8_t a = 1;
  volatile uint8_t b = 0;
  volatile uint8_t c = a/b;
}

extern void idt_handler(const interrupt_frame *frame)
{
  terminal_print("\n\n");

  switch (frame->info.vector)
  {
  case 0:
    terminal_print("Division by zero");
    break;
  default:
    terminal_print("Unknown error");
    break;
  }

  terminal_print(" (\nvector = ");
  terminal_print_uint(frame->info.vector);

  terminal_print(";\nerror code = ");
  terminal_print_uint(frame->info.error_code);

  terminal_print(";\n%eip = ");
  terminal_print_uint(frame->iret.eip);

  terminal_print(";\n%edi = ");
  terminal_print_uint(frame->regs.edi);

  terminal_print(";\n%esi = ");
  terminal_print_uint(frame->regs.esi);

  terminal_print(";\n%ebp = ");
  terminal_print_uint(frame->regs.ebp);

  terminal_print(";\n%esp = ");
  terminal_print_uint(frame->regs.esp);

  terminal_print(";\n%ebx = ");
  terminal_print_uint(frame->regs.ebx);

  terminal_print(";\n%edx = ");
  terminal_print_uint(frame->regs.edx);

  terminal_print(";\n%ecx = ");
  terminal_print_uint(frame->regs.ecx);

  terminal_print(";\n%eax = ");
  terminal_print_uint(frame->regs.eax);

  terminal_print(";\n)\n\n");

  while (1)
  {
    __asm__ volatile ("cli; hlt");
  }
}
