typedef enum {
  COLOR_BLACK = 0x00,
  COLOR_WHITE = 0x0F,
} Color;

void fill_screen(Color foreground, Color background, char character);
