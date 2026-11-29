#include <stdint.h>

#include "terminal.h"
#include "vga/vga.h"

static TerminalState state = {};

void clear_screen()
{
  fill_screen(COLOR_WHITE, COLOR_BLACK, ' ');
}

void terminal_init()
{
  state = (TerminalState) {
    .position = {.row = 0, .col = 0},
  };

  clear_screen();
  set_cursor(0, 0);
}

void terminal_set_cursor(Position position)
{
  set_cursor(position.row, position.col);
}

void terminal_putchar(char character)
{
  put(character, state.position.row, state.position.col);

  state.position.col++;

  if (state.position.col == WIDTH) {
    state.position.col = 0;
    state.position.row++;
  }

  set_cursor(state.position.row, state.position.col);
}

