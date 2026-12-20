#include <stdint.h>

#include "idt.h"

#include "cpu.h"
#include "pic/pic.h"
#include "terminal/terminal.h"

#define IDT_SIZE 256

extern const uintptr_t isr_stub_table[32];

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

static idt_entry idt[IDT_SIZE];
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
  constexpr uint8_t PIC_MASTER_OFFSET = 32;
  constexpr uint8_t PIC_SLAVE_OFFSET = PIC_MASTER_OFFSET + 8;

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

extern void idt_handler(const interrupt_frame *frame)
{
  terminal_print("\n\n");

  switch (frame->info.vector)
  {
  case 0:
    terminal_print("Division by zero");
    break;
  case 1:
    terminal_print("Debug");
    break;
  case 2:
    terminal_print("Non-maskable interrupt");
    break;
  case 3:
    terminal_print("Breakpoint");
    break;
  case 4:
    terminal_print("Overflow");
    break;
  case 5:
    terminal_print("Bound range exceeded");
    break;
  case 6:
    terminal_print("Invalid opcode");
    break;
  case 7:
    terminal_print("Device not available");
    break;
  case 8:
    terminal_print("Double fault");
    break;
  case 9:
    terminal_print("Coprocessor segment overrun");
    break;
  case 10:
    terminal_print("Invalid TSS");
    break;
  case 11:
    terminal_print("Segment not present");
    break;
  case 12:
    terminal_print("Stack-segment fault");
    break;
  case 13:
    terminal_print("General protection fault");
    break;
  case 14:
    terminal_print("Page fault");
    break;
  case 16:
    terminal_print("x87 floating-point exception");
    break;
  case 17:
    terminal_print("Alignment check");
    break;
  case 18:
    terminal_print("Machine check");
    break;
  case 19:
    terminal_print("SIMD floating-point exception");
    break;
  case 20:
    terminal_print("Virtualization exception");
    break;
  case 21:
    terminal_print("Control protection exception");
    break;
  case 28:
    terminal_print("Hypervisor injection exception");
    break;
  case 29:
    terminal_print("VMM communication exception");
    break;
  case 30:
    terminal_print("Security exception");
    break;
  case 15:
  case 22:
  case 23:
  case 24:
  case 25:
  case 26:
  case 27:
  case 31:
    terminal_print("Reserved");
    break;
  default:
    terminal_print("Unknown interrupt");
    break;
  }

  terminal_print(" (\nvector = ");
  terminal_print_dec_uint(frame->info.vector);

  terminal_print(";\nerror code = ");
  terminal_print_dec_uint(frame->info.error_code);

  terminal_print(";\n%eip = ");
  terminal_print_hex_uint(frame->iret.eip);

  terminal_print(";\ncs = ");
  terminal_print_hex_uint(frame->iret.cs);

  terminal_print(";\neflags = ");
  terminal_print_hex_uint(frame->iret.eflags);

  terminal_print(";\n%edi = ");
  terminal_print_dec_uint(frame->regs.edi);

  terminal_print(";\n%esi = ");
  terminal_print_dec_uint(frame->regs.esi);

  terminal_print(";\n%ebp = ");
  terminal_print_hex_uint(frame->regs.ebp);

  terminal_print(";\n%esp = ");
  terminal_print_hex_uint(frame->regs.esp);

  terminal_print(";\n%ebx = ");
  terminal_print_dec_uint(frame->regs.ebx);

  terminal_print(";\n%edx = ");
  terminal_print_dec_uint(frame->regs.edx);

  terminal_print(";\n%ecx = ");
  terminal_print_dec_uint(frame->regs.ecx);

  terminal_print(";\n%eax = ");
  terminal_print_dec_uint(frame->regs.eax);

  terminal_print(";\n)\n\n");

  while (1)
  {
    __asm__ volatile ("cli; hlt");
  }
}
