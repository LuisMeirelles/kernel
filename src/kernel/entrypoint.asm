BITS 32

section .text
  global _start

extern kmain
extern bss_start
extern bss_end

_start:
  MOV esp, stack_top
  CLD
  MOV edi, bss_start

  ; empty .bss
  ; MOV ecx, (bss_end - bss_start) / 4
  MOV ecx, bss_end
  SUB ecx, edi
  SHR ecx, 2

  XOR eax, eax

  REP stosd

  CALL kmain

  .halt:
    hlt
    JMP .halt

section .bss
align 16

stack_bottom:
  resb 16384
stack_top:
