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

typedef enum
{
  KEY_SPECIAL_START = 0x80,
  ESC = KEY_SPECIAL_START,
  BACKSPACE,
  TAB,
  RETURN,
  CTRL,
  SHIFT,
  RSHIFT,
  ALT,
  CAPS_LOCK,
  F1,
  F2,
  F3,
  F4,
  F5,
  F6,
  F7,
  F8,
  F9,
  F10,
  F11,
  F12,
  KEY_SPECIAL_END = CAPS_LOCK,
} SpecialKeys;

static constexpr unsigned char scancode_mapping[] = {
  0x0,
  ESC, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', BACKSPACE,
  TAB, 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', RETURN,
  CTRL, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
  SHIFT, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', RSHIFT,

  '*', ALT, ' ', CAPS_LOCK,

  F1, F2, F3, F4, F5, F6, F7, F8, F9, F10,
};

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
  const uint8_t scancode = fetch_scancode();
  const unsigned char character = scancode_mapping[scancode];

  const bool is_special_key = character >= KEY_SPECIAL_START && character <= KEY_SPECIAL_END;
  const bool is_f_key = (scancode >= 0x3B && scancode <= 0x44) // F1 - F10
    || (scancode >= 0x57 && scancode <= 0x58); // F11 - F12

  // 0xE0 means multibyte key. not handling it for now
  static bool extended = false;

  if (scancode == 0xE0)
  {
    extended = true;
    return;
  }

  if (extended)
  {
    extended = false;
    return;
  }
  // end of the extended gambiarra

  // special keys and F-keys are also ignored for now
  if (is_special_key || is_f_key)
  {
    return;
  }

  if (scancode >> 7 != 1)
  {
    terminal_putchar((char) character);
  }
}
