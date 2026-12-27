//
// Created by meirelles on 12/27/26.
//

#include "irq.h"

#include <stdint.h>

#include "interrupts/interrupts.h"
#include "interrupts/pic/pic.h"
#include "terminal/terminal.h"

static irq_handler_t handlers[16];

void irq_registrar(const uint8_t number, const irq_handler_t handler)
{
  handlers[number] = handler;
}

void irq_handler(const interrupt_frame *frame)
{
  const uint8_t number = frame->info.vector - 32;

  handlers[number]();
  pic_send_eoi(number);
}
