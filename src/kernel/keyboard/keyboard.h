//
// Created by meirelles on 12/20/26.
//

#pragma once

#include <stdint.h>

constexpr uint8_t KEYBOARD_READ_BUFFER_SIZE = 255;

void handle_keyboard();
void keyboard_init();
/**
 * @param return_buffer a buffer that will handle at most 254 stored chars + \0
 */
void keyboard_gets(char* return_buffer);
