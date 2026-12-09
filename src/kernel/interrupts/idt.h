#pragma once

#include <stdint.h>

constexpr uint8_t TYPE_ATTR = 0b10001110;

typedef struct __attribute__ ((packed)) {
  uint16_t offset_low;
  uint16_t selector;
  uint8_t zero;
  uint8_t type_attr;
  uint16_t offset_high;
} idt_entry;

typedef struct __attribute__ ((packed)) {
  uint16_t limit;
  uint32_t base;
} idt_ptr;

void idt_init();
