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

static void break_line()
{
  state.position.col = 0;

  if (state.position.row < HEIGHT - 1) {
    state.position.row++;
  } else {
    scroll();
  }
}

void terminal_putchar(char character)
{
  if (character == '\n')
  {
    if (state.position.col > 0)
    {
      break_line();
    }
  } else {
    put(character, state.position.row, state.position.col);

    if (state.position.col == WIDTH - 1) {
      break_line();
    } else {
      state.position.col++;
    }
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

