#include <stdint.h>

void kmain()
{
  volatile uint16_t *video_mmio;

  video_mmio = (volatile uint16_t *)0xB8000;

  volatile uint16_t *c = video_mmio;

  for (int i = 0; i < 80 * 25; i+=2,c++)
  {
    *c = 0x0F20;
  }

  *video_mmio = 0x0F41;
}
