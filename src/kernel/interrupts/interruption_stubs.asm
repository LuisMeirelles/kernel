BITS 32

section .text
  global isr0
  extern idt_handler

isr0:
  PUSH 0 ; fake error code
  PUSH 0 ; vector number

  PUSHA

  PUSH esp

  CALL idt_handler

  POPA

  ADD esp, 8

  IRET
