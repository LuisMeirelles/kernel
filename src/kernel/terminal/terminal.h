#pragma once

#include <stdint.h>

typedef struct {
  uint8_t row;
  uint8_t col;
} Position;

typedef struct {
  Position position;
} TerminalState;

[[noreturn]] void panic(const char *string);

void terminal_clear_screen();
void terminal_init();
void terminal_putchar(char character);
void terminal_print(const char *string);
void terminal_print_dec_uint(uint32_t number);
void terminal_print_dec_int(int32_t number);
void terminal_print_hex_uint(uint32_t number);
