//
// Created by meirelles on 12/20/26.
//

#pragma once

#include <stdint.h>

#include "interrupts/interrupts.h"

void pic_init(uint8_t master_offset, uint8_t slave_offset);
void pic_handler(const interrupt_frame *frame);
void pic_send_eoi(uint8_t irq_number);
void pic_unmask_line(uint8_t irq_number);
