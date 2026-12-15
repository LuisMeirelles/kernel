//
// Created by meirelles on 12/15/26.
//

#pragma once

#include <stdint.h>

typedef struct __attribute__ ((packed))
{
    uint16_t limit;
    uint32_t base;
} pseudo_descriptor;

[[maybe_unused]] static void lidt(pseudo_descriptor* descriptor_ptr)
{
    __asm__ volatile ("lidt %0" : : "m"(*descriptor_ptr));
}

[[maybe_unused]] static uint16_t get_cs()
{
    uint16_t cs;

    __asm__ ("mov %%cs, %0" : "=r"(cs));

    return cs;
}
