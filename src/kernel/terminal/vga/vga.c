#include <stdint.h>

#include "vga.h"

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
