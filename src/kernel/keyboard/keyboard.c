//
// Created by meirelles on 12/20/26.
//

#include "keyboard.h"

#include <stdint.h>

#include "../io.h"
#include "../terminal/terminal.h"
#include "interrupts/irq/irq.h"
#include "interrupts/pic/pic.h"

static constexpr uint8_t KEYBOARD_CONTROLLER_PORT = 0x60;
static constexpr uint8_t KEYBOARD_IRQ = 1;

static uint8_t fetch_scancode()
{
  return inb(KEYBOARD_CONTROLLER_PORT);
}

void keyboard_init()
{
  irq_registrar(KEYBOARD_IRQ, handle_keyboard);
  pic_unmask_line(KEYBOARD_IRQ);
}

void handle_keyboard()
{
  terminal_print("keyboard activated: ");

  const uint8_t scancode = fetch_scancode();

  terminal_print_hex_uint(scancode);
  terminal_putchar('\n');
}
