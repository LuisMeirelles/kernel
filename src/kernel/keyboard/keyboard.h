//
// Created by meirelles on 12/20/26.
//

#pragma once

#include <stdint.h>

constexpr uint8_t KEYBOARD_READ_BUFFER_SIZE = 255;

void handle_keyboard();
void keyboard_init();

/**
 *
 * @param character a pointer that receives the typed character
 * @return true if the read was successful and false otherwise
 */
[[nodiscard]]
bool keyboard_try_getchar(char *character);
