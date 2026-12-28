#pragma once

#define WIDTH 80
#define HEIGHT 25

typedef enum : uint8_t {
  COLOR_BLACK = 0x00,
  COLOR_WHITE = 0x0F,
} Color;

void fill_screen(Color foreground, Color background, char character);
void set_cursor(uint8_t row, uint8_t col);
void put(char character, uint8_t row, uint8_t col);
void scroll();
