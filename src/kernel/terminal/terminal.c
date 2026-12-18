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
    break_line();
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

void terminal_print_uint(const uint32_t number)
{
  uint32_t num = number;
  uint32_t div = 1;

  while (num / div >= 10)
  {
    div *= 10;
  }

  while (div > 0)
  {
    terminal_putchar((char) ('0' + (num / div)));

    num %= div;
    div /= 10;
  }
}

void terminal_print_int(const int32_t number)
{
  if (number < 0)
  {
    terminal_putchar('-');
    terminal_print_uint(0u - (uint32_t) number);
  }
  else
  {
    terminal_print_uint('0' + number);
  }
}

