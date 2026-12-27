//
// Created by meirelles on 12/27/26.
//

#pragma once

#include <stdint.h>

#include "interrupts/interrupts.h"

typedef void (*irq_handler_t)();

void irq_registrar(uint8_t number, irq_handler_t handler);

void irq_handler(const interrupt_frame *frame);
