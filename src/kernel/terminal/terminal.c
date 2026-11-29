#include <stdint.h>

#include "terminal.h"
#include "vga/vga.h"

static TerminalState state = {};

void terminal_clear_screen()
{
  fill_screen(COLOR_WHITE, COLOR_BLACK, ' ');
}

void terminal_init()
{
  state = (TerminalState) {
    .position = {.row = 0, .col = 0},
  };

  terminal_clear_screen();
  set_cursor(0, 0);
}

void terminal_set_cursor(Position position)
{
  set_cursor(position.row, position.col);
}

static void break_line()
{
  state.position.col = 0;
  state.position.row++;
}

void terminal_putchar(char character)
{
  if (character == '\n')
  {
    break_line();

    return;
  }

  put(character, state.position.row, state.position.col);

  state.position.col++;

  if (state.position.col == WIDTH) {
    break_line();
  }

  set_cursor(state.position.row, state.position.col);
}

void terminal_print(const char *string)
{
  const char *c = string;

  while (*c != '\0')
  {
    terminal_putchar(*c);
    c++;
  }
}

