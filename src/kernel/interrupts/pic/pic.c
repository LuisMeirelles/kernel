//
// Created by meirelles on 12/20/26.
//

#include "pic.h"

#include "../../io.h"
#include "keyboard/keyboard.h"
#include "terminal/terminal.h"

static constexpr uint16_t MASTER_COMMAND_PORT = 0x20;
static constexpr uint16_t MASTER_DATA_PORT = 0x21;

static constexpr uint16_t SLAVE_COMMAND_PORT = 0xA0;
static constexpr uint16_t SLAVE_DATA_PORT = 0xA1;

static void init_master(const uint8_t offset, const uint8_t slave_bitmask_mapping)
{
  outb(MASTER_COMMAND_PORT, 0b10001);
  outb(MASTER_DATA_PORT, offset);
  outb(MASTER_DATA_PORT, slave_bitmask_mapping);
  outb(MASTER_DATA_PORT, 1);
}

static void init_slave(const uint8_t offset, const uint8_t slave_line)
{
  outb(SLAVE_COMMAND_PORT, 0b10001);
  outb(SLAVE_DATA_PORT, offset);
  outb(SLAVE_DATA_PORT, slave_line);
  outb(SLAVE_DATA_PORT, 1);
}

static void mask_all()
{
  outb(MASTER_DATA_PORT, 0xFF);
  outb(SLAVE_DATA_PORT, 0xFF);
}

static void send_eoi()
{
  outb(MASTER_COMMAND_PORT, 0b00100000);
}

void pic_init(const uint8_t master_offset, const uint8_t slave_offset)
{
  constexpr uint8_t SLAVE_LINE = 2;

  init_master(master_offset, 1 << SLAVE_LINE);
  init_slave(slave_offset, SLAVE_LINE);

  mask_all();

  const uint8_t master_mask = inb(MASTER_DATA_PORT);

  outb(MASTER_DATA_PORT, master_mask & 0b11111101);
}

void pic_handler(const interrupt_frame* frame)
{
  switch (frame->info.vector)
  {
  case 33:
    handle_keyboard();
    send_eoi();
    break;

  default:
    terminal_print("Unknown hardware interrupt (vector = ");
    terminal_print_dec_uint(frame->info.vector);
    terminal_print(")\n");
  }
}
