#include <stdint.h>

static void clear_screen()
{
  volatile uint16_t *video_mmio;

  video_mmio = (volatile uint16_t *)0xB8000;

  volatile uint16_t *c = video_mmio;

  for (int i = 0; i < 80 * 25; i+=2,c++)
  {
    *c = 0x0F20;
  }
}

void terminal_init()
{
  clear_screen();
}

