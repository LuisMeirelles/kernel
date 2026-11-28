#include <stdint.h>

#include "terminal.h"
#include "vga/vga.h"

void clear_screen()
{
  fill_screen(COLOR_WHITE, COLOR_BLACK, ' ');
}

void terminal_init()
{
  clear_screen();
  set_cursor(0, 0);
}

void terminal_set_cursor(Position position)
{
  set_cursor(position.row, position.col);
}

