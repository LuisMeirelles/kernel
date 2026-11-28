#include <stdint.h>

#include "terminal.h"
#include "vga/vga.h"

static void clear_screen()
{
  fill_screen(COLOR_WHITE, COLOR_BLACK, ' ');
}

void terminal_init()
{
  clear_screen();
}

