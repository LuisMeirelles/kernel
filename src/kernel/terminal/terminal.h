typedef struct {
  uint8_t row;
  uint8_t col;
} Position;

typedef struct {
  Position position;
} TerminalState;

void terminal_clear_screen();
void terminal_init();
void terminal_set_cursor(Position position);
void terminal_putchar(char character);
void terminal_print(const char *string);
