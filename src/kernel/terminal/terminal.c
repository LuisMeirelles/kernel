#include "terminal.h"
#include "vga/vga.h"

static TerminalState state = {};

void panic(const char *string)
{
  terminal_print(string);

  while (1)
  {
    __asm__ volatile ("cli; hlt");
  }
}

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

void terminal_putchar(const char character)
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

static void terminal_print_uint(const uint32_t number, const uint8_t base, const char *prefix)
{
  uint32_t num = number;
  uint32_t div = 1;

  while (num / div >= base)
  {
    div *= base;
  }

  if (prefix != nullptr)
  {
    terminal_print(prefix);
  }

  while (div > 0)
  {
    const uint32_t result = num / div;

    if (result <= 9)
    {
      terminal_putchar((char) ('0' + result));
    } else
    {
      terminal_putchar((char) ('A' + (result - 10)));
    }

    num %= div;
    div /= base;
  }
}

static void terminal_print_int(const int32_t number, const uint8_t base, const char *prefix)
{
  uint32_t character = 0;

  if (number < 0)
  {
    terminal_putchar('-');
    character = 0 - (uint32_t) number;
  }
  else
  {
    character = '0' + number;
  }

  terminal_print_uint(character, base, prefix);
}

void terminal_print_dec_uint(const uint32_t number)
{
  terminal_print_uint(number, 10, nullptr);
}

void terminal_print_dec_int(const int32_t number)
{
  terminal_print_int(number, 10, nullptr);
}

void terminal_print_hex_uint(const uint32_t number)
{
  terminal_print_uint(number, 16, "0x");
}
