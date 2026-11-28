#include <stdint.h>

#include "vga.h"
#include "../../io.h"

void fill_screen(const Color foreground, const Color background, const char character)
{
  Color color = ((background << 4) & 0xF0) | (foreground & 0x0F);

  volatile uint16_t *video_mmio;

  video_mmio = (volatile uint16_t *)0xB8000;

  volatile uint16_t *c = video_mmio;

  for (int i = 0; i < 80 * 25; i++, c++)
  {
    *c = (color << 8) | character;
  }
}

void set_cursor(uint8_t row, uint8_t col)
{
  uint16_t position = row * 80 + col;

  outb(0x3D4, 0x0E);
  outb(0x3D5, position >> 8);

  outb(0x3D4, 0x0F);
  outb(0x3D5, position & (uint16_t)0x00FF);
}

