%macro ISR_NOERR 1
  PUSH 0 ; fake error code
  PUSH %1 ; vector number
%endmacro

%macro ISR_ERR 1
  PUSH %1 ; vector number
%endmacro


BITS 32

section .text
  global isr0
  extern idt_handler

isr0:
  ISR_NOERR 0
  JMP common_stub

common_stub:
  PUSHA

  PUSH esp

  CALL idt_handler

  POPA

  ADD esp, 8

  IRET
