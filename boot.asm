ORG 0x7c00
BITS 16

CODE_OFFSET equ gdt_code - gdt_start
DATA_OFFSET equ gdt_data - gdt_start

_start:
  JMP SHORT start
  NOP

times 33 db 0

start:
  JMP 0:step2

step2:
  cli

  MOV ax, 0
  MOV ds, ax
  MOV es, ax
  MOV ss, ax
  MOV sp, 0x7c00

  sti
  cld

  MOV [boot_drive], dl

  MOV si, message
  CALL print

  ; here we can load the 2nd sector w/ kernel code
  MOV al, 1
  MOV cl, 2
  MOV bx, 0x7e00

  CALL read_sectors

  ; enter protected mode
  cli ; just while we don't have IDT

  LGDT [gdt_descriptor]

  ; set PE (protection enable) bit
  MOV eax, cr0
  OR eax, 1
  MOV cr0, eax

  JMP CODE_OFFSET:pm_start

; AL = amount of sectors
; CL = initial sector (1-based)
; BX = target address (ES = 0)
read_sectors:
  PUSH ax

  MOV ah, 2
  MOV ch, 0
  MOV dh, 0
  MOV dl, [boot_drive]

  INT 0x13

  POP dx      ; DL = claimed amount
  CMP al, dl  ; AL = read amount

  JNE disk_error

  RET

disk_error:
  MOV si, err_msg
  CALL print
  JMP halt

halt:
  hlt
  JMP halt

print:
  MOV bx, 0

  .loop:
    LODSB

    CMP al, 0
    JE .done
    CALL print_char
    JMP .loop

  .done:
    RET

print_char:
  MOV ah, 0Eh
  INT 0x10

  RET

gdt_start:
  gdt_null:
    dq 0

  gdt_code:
    dw 0xFFFF ; limit = 4GB
    dw 0 ; base = 0
    db 0 ; base = 0
    db 0b10011010 ; P = present (not virtual)|DPL = ring0|S = code/data segment|TYPE = execute, readable
    db 0b11001111 ; G = 4KB steps|D/B = 32 bit, not 16|L = not extended (32, not 64 bit)|AVL|SEG_LIMIT
    db 0 ; base = 0

  gdt_data:
    dw 0xFFFF ; limit = 4GB
    dw 0 ; base = 0
    db 0 ; base = 0
    db 0b10010010 ; P = present (not virtual)|DPL = ring0|S = code/data segment|TYPE = r/w
    db 0b11001111 ; G = 4KB steps|D/B = 32 bit, not 16|L = not extended (32, not 64 bit)|AVL|SEG_LIMIT
    db 0 ; base = 0
gdt_end:

gdt_descriptor:
  dw gdt_end - gdt_start - 1
  dd gdt_start

message: db 'Hello world', 0x0D, 0x0A, 0x00
err_msg: db 'error while trying to read the disk', 0x00
boot_drive: db 0

BITS 32
pm_start:
  MOV ax, DATA_OFFSET

  MOV ds, ax
  MOV es, ax
  MOV fs, ax
  MOV gs, ax
  MOV ss, ax
  MOV esp, 0x90000

  JMP stage2

TIMES 510 - ($ - $$) DB 0
DW 0xAA55


; setor 2

stage2:
  ; clear screen
  MOV edi, 0xB8000
  MOV ax, 0x0720
  MOV ecx, 80 * 25

  REP STOSW

  ; writes out in video memory
  MOV byte [0xB8000], 'A'
  MOV byte [0xB8001], 0x0F

  JMP halt


TIMES 1024 - ($ - $$) DB 0

