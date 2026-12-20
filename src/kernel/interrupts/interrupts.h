//
// Created by meirelles on 12/20/26.
//

#pragma once

#include <stdint.h>

typedef struct interrupt_frame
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
