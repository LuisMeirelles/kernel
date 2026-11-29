#include <stdint.h>

#include "terminal/terminal.h"

void kmain()
{
  terminal_init();
  
  terminal_putchar('L');
  terminal_putchar('u');
  terminal_putchar('i');
  terminal_putchar('s');
}
