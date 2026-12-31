//
// Created by meirelles on 12/20/26.
//

#include "keyboard.h"

#include <stdint.h>

#include "../io.h"
#include "interrupts/irq/irq.h"
#include "interrupts/pic/pic.h"

#define IS_MAKE_CODE(scancode) (scancode >> 7 != 1)
#define IS_BREAK_CODE(scancode) (scancode >> 7 == 1)

#define GET_CHARACTER(scancode) ((state.shift_pressed ? shifted_scancode_mapping : scancode_mapping)[scancode])
#define IS_SPECIAL_KEY(character) (character >= KEY_SPECIAL_START && character <= KEY_SPECIAL_END)

#define IS_SHIFT_KEY(character) (character == KEY_SHIFT || character == KEY_RSHIFT)

typedef struct
{
  bool shift_pressed;

  // TODO
  bool caps_lock_enabled;
} State;

static State state = {
  .shift_pressed = false,
  .caps_lock_enabled = false,
};

static constexpr uint8_t KEYBOARD_CONTROLLER_PORT = 0x60;
static constexpr uint8_t KEYBOARD_IRQ = 1;

typedef enum : unsigned char
{
  KEY_NONE,
  KEY_SPECIAL_START = 0x80,
  KEY_ESC = KEY_SPECIAL_START,
  KEY_BACKSPACE,
  KEY_TAB,
  KEY_RETURN,
  KEY_CTRL,
  KEY_SHIFT,
  KEY_RSHIFT,
  KEY_ALT,
  KEY_CAPS_LOCK,
  KEY_F1,
  KEY_F2,
  KEY_F3,
  KEY_F4,
  KEY_F5,
  KEY_F6,
  KEY_F7,
  KEY_F8,
  KEY_F9,
  KEY_F10,
  KEY_NUM_LOCK,
  KEY_SCROLL_LOCK,
  KEY_SYS_RQ,
  KEY_F11,
  KEY_F12,
  KEY_SPECIAL_END = KEY_F12,
} KeyCode;

static constexpr unsigned char scancode_mapping[] = {
  KEY_NONE,
  KEY_ESC, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', KEY_BACKSPACE,
  KEY_TAB, 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', KEY_RETURN,
  KEY_CTRL, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
  KEY_SHIFT, KEY_NONE, 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', KEY_RSHIFT,

  '*', KEY_ALT, ' ', KEY_CAPS_LOCK,

  KEY_F1, KEY_F2, KEY_F3, KEY_F4, KEY_F5, KEY_F6, KEY_F7, KEY_F8, KEY_F9, KEY_F10,

  KEY_NUM_LOCK, KEY_SCROLL_LOCK,
  '7', '8', '9', '-',
  '4', '5', '6', '+',
  '1', '2', '3',
  '0', '.', KEY_SYS_RQ, KEY_NONE, KEY_NONE,

  KEY_F11, KEY_F12,
};

static constexpr unsigned char shifted_scancode_mapping[] = {
  KEY_NONE,
  KEY_ESC, '!', '@', '#', '$', '%', KEY_NONE, '&', '*', '(', ')', '_', '+', KEY_BACKSPACE,
  KEY_TAB, 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', KEY_RETURN,
  KEY_CTRL, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
  KEY_SHIFT, KEY_NONE, 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', KEY_RSHIFT,

  '*', KEY_ALT, ' ', KEY_CAPS_LOCK,

  KEY_F1, KEY_F2, KEY_F3, KEY_F4, KEY_F5, KEY_F6, KEY_F7, KEY_F8, KEY_F9, KEY_F10,

  KEY_NUM_LOCK, KEY_SCROLL_LOCK,
  '7', '8', '9', '-',
  '4', '5', '6', '+',
  '1', '2', '3',
  '0', '.', KEY_SYS_RQ, KEY_NONE, KEY_NONE,

  KEY_F11, KEY_F12,
};

static char buffer[KEYBOARD_READ_BUFFER_SIZE];
static uint8_t write_index = 0;
static uint8_t read_index = 0;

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
  uint8_t scancode = fetch_scancode();

  const bool is_f_key = (scancode >= 0x3B && scancode <= 0x44) // F1 - F10
    || (scancode >= 0x57 && scancode <= 0x58); // F11 - F12

  /*terminal_print_hex_uint(scancode);
  terminal_putchar('\n');*/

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

  // F-keys are also ignored for now
  if (is_f_key)
  {
    return;
  }

  const bool released = IS_BREAK_CODE(scancode);
  const unsigned char character = GET_CHARACTER(scancode & 0b0111111);
  const bool is_special_key = IS_SPECIAL_KEY(character);

  if (IS_SHIFT_KEY(character))
  {
    state.shift_pressed = !released;
    return;
  }

  if (is_special_key)
  {
    return;
  }

  if (!released)
  {
    const uint8_t next_index = (write_index + 1) % KEYBOARD_READ_BUFFER_SIZE;

    if (next_index == read_index)
    {
      return;
    }

    buffer[write_index] = (char)character;

    write_index = next_index;
  }
}

bool keyboard_try_getchar(char *character)
{
  read_index = read_index % KEYBOARD_READ_BUFFER_SIZE;

  if (read_index == write_index)
  {
    return false;
  }

  *character = buffer[read_index++];

  return true;
}
