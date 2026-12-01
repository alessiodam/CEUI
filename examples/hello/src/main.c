#include <ui.h>

static const char *const keys[UI_SOFTKEYS] = {NULL, NULL, NULL, NULL, "Quit"};

int main(void)
{
  int presses = 0;

  ui_init();
  while (ui_frame()) {
    if (ui_softkeys(keys) == UI_F5) ui_quit();
    ui_titlebar("Hello", NULL);
    ui_text("Press enter on the button below.");
    if (ui_button("Press me")) presses++;
    ui_label(ui_fmt("Pressed %d times", presses));
  }
  ui_exit();
  return 0;
}
