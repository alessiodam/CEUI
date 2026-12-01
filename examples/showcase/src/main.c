#include "screens.h"
#include "theme.h"

#define HOME_ROW_HEIGHT 28

typedef struct {
  const char *title;
  const char *summary;
  void (*show)(void);
} screen_t;

static const screen_t screens[] = {
    {"Controls", "Buttons, switches, sliders and pickers", controls_screen},
    {"Reading", "Wrapped text in a scrolling page", reading_screen},
    {"Forms", "Text fields, numbers and a notes area", forms_screen},
    {"Files", "A table of 500 files with menus and dialogs", files_screen},
    {"Layout", "Tabs, a launcher, panels and a keypad", layout_screen},
    {"Canvas", "Custom drawing, sprites and animation", canvas_screen},
    {"Looks", "Dark mode, accents and button styles", looks_screen},
};

static const screen_t *current;
static ui_list_t home;

static void home_screen(void)
{
  ui_list_begin(&home, ARRAY_LEN(screens), HOME_ROW_HEIGHT, UI_FILL);
  for (int i; ui_list_next(&home, &i);) {
    ui_label(screens[i].title);
    ui_caption(screens[i].summary);
  }
  int picked = ui_list_end(&home);
  if (picked >= 0) current = &screens[picked];
}

static void handle_softkeys(void)
{
  const char *labels[UI_SOFTKEYS] = {theme_dark ? "Light" : "Dark", NULL, NULL, current ? "Home" : NULL, "Quit"};
  int key = ui_softkeys(labels);

  if (key == UI_F1) {
    theme_dark = !theme_dark;
    theme_apply();
  }
  if (key == UI_F4) current = NULL;
  if (key == UI_F5) ui_quit();
}

int main(void)
{
  ui_init();
  theme_apply();
  while (ui_frame()) {
    handle_softkeys();
    if (current) {
      ui_titlebar(current->title, NULL);
      current->show();
      if (ui_key_pressed(sk_Clear)) current = NULL;
    } else {
      ui_titlebar("CEUI tour", ui_fmt("%u demos", (unsigned)ARRAY_LEN(screens)));
      home_screen();
    }
  }
  ui_exit();
  return 0;
}
