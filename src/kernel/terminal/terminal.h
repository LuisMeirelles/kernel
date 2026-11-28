typedef struct {
  uint8_t row;
  uint8_t col;
} Position;

void clear_screen();
void terminal_init();
void terminal_set_cursor(Position position);
