//
// Created by meirelles on 12/27/26.
//

#include <stdint.h>

#include "interrupts.h"

#include "../terminal/terminal.h"
#include "irq/irq.h"

static constexpr uint8_t PIC_MASTER_OFFSET = 32;
static constexpr uint8_t PIC_SLAVE_OFFSET = PIC_MASTER_OFFSET + 8;

extern void interrupt_handler(const interrupt_frame* frame)
{
  if (frame->info.vector <= 31)
  {
    terminal_print("\n\n");

    char* messages[] = {
      "Division by zero",
      "Debug",
      "Non-maskable interrupt",
      "Breakpoint",
      "Overflow",
      "Bound range exceeded",
      "Invalid opcode",
      "Device not available",
      "Double fault",
      "Coprocessor segment overrun",
      "Invalid TSS",
      "Segment not present",
      "Stack-segment fault",
      "General protection fault",
      "Page fault",
      "Reserved",
      "x87 floating-point exception",
      "Alignment check",
      "Machine check",
      "SIMD floating-point exception",
      "Virtualization exception",
      "Control protection exception",
      "Reserved",
      "Reserved",
      "Reserved",
      "Reserved",
      "Reserved",
      "Reserved",
      "Hypervisor injection exception",
      "VMM communication exception",
      "Security exception",
      "Reserved",
    };

    terminal_print(messages[frame->info.vector]);
  }
  else
  {
    if (frame->info.vector >= PIC_MASTER_OFFSET && frame->info.vector < PIC_SLAVE_OFFSET + 8)
    {
      irq_handler(frame);
      return;
    }

    terminal_print("Unknown interrupt");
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

  panic(";\n)\n\n");
}
