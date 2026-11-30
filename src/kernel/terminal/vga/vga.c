#include <stdint.h>

#include "vga.h"
#include "../../io.h"

#define ADDR_VIDEO_MMIO ((volatile uint16_t *)0xB8000)

void fill_screen(const Color foreground, const Color background, const char character)
{
  Color color = ((background << 4) & 0xF0) | (foreground & 0x0F);

  volatile uint16_t *video_mmio;

  video_mmio = ADDR_VIDEO_MMIO;

  volatile uint16_t *c = video_mmio;

  for (int i = 0; i < 80 * 25; i++, c++)
  {
    *c = (color << 8) | character;
  }
}

static uint16_t get_position(uint8_t row, uint8_t col)
{
  return row * 80 + col;
}

void set_cursor(uint8_t row, uint8_t col)
{
  uint16_t position = get_position(row, col);

  outb(0x3D4, 0x0E);
  outb(0x3D5, position >> 8);

  outb(0x3D4, 0x0F);
  outb(0x3D5, position & (uint16_t)0x00FF);
}

void put(char character, uint8_t row, uint8_t col)
{
  uint16_t position = get_position(row, col);

  volatile uint16_t *video_mmio = ADDR_VIDEO_MMIO + position;

  Color color = ((COLOR_BLACK << 4) & 0xF0) | (COLOR_WHITE & 0x0F);
  *video_mmio = (color << 8) | character;
}

void scroll()
{
  volatile uint16_t *video_mmio = ADDR_VIDEO_MMIO;

  for (int i = 1; i < HEIGHT; i++)
  {
    for (int j = 0; j < WIDTH; j++)
    {
      video_mmio[(i - 1) * 80 + j] = video_mmio[i * 80 + j];

    // put(0x30 + i % 10, 24, 79);
    // put(0x30 + i / 10, 24, 78);
      // if (i == HEIGHT - 1) {
        video_mmio[i * 80 + j] = 0x0F20;
      // }
    }
  }
}

