//
// Created by meirelles on 12/20/26.
//

#include "pic.h"

#include "../../io.h"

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
  outb(MASTER_DATA_PORT, 0b11111011);
  outb(SLAVE_DATA_PORT, 0xFF);
}

void pic_unmask_line(const uint8_t irq_number)
{
  uint8_t line = irq_number;
  uint8_t data_port = MASTER_DATA_PORT;

  if (irq_number >= 8)
  {
    data_port = SLAVE_DATA_PORT;
    line -= 8;
  }

  uint8_t lines_mask = inb(data_port);

  lines_mask = ~(1 << line) & lines_mask;

  outb(data_port, lines_mask);
}

void pic_send_eoi(const uint8_t irq_number)
{
  if (irq_number >= 8)
  {
    outb(SLAVE_COMMAND_PORT, 0x20);
  }

  outb(MASTER_COMMAND_PORT, 0x20);
}

void pic_init(const uint8_t master_offset, const uint8_t slave_offset)
{
  constexpr uint8_t SLAVE_LINE = 2;

  init_master(master_offset, 1 << SLAVE_LINE);
  init_slave(slave_offset, SLAVE_LINE);

  mask_all();
}
