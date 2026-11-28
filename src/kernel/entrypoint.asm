BITS 32

section .text
  global _start

extern kmain

_start:
  CALL kmain

  .halt:
    hlt
    JMP .halt

