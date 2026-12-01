#include <sys/power.h>
#include "screens.h"
#include "theme.h"

#define LAUNCHER_COLUMNS 3
#define TILE_HEIGHT 44
#define KEYPAD_COLUMNS 4
#define KEY_HEIGHT 22
#define BATTERY_FULL 4
#define SIDEBAR_WIDTH 104
#define FIXED_WIDTH 48
#define DECIMAL 10
#define ENTRY_LIMIT 10000000L

enum { TAB_LAUNCHER, TAB_PANELS, TAB_KEYPAD, TAB_COUNT };

typedef struct {
  const uint8_t *glyph;
  const char *name;
} launcher_app_t;

static const char *const tab_names[TAB_COUNT] = {"Launcher", "Panels", "Keypad"};

static const uint8_t glyph_calc[] = {0x7E, 0x42, 0x7E, 0x5A, 0x7E, 0x5A, 0x7E, 0x00};
static const uint8_t glyph_chart[] = {0x01, 0x03, 0x0B, 0x1B, 0x5B, 0xDB, 0xFF, 0x00};
static const uint8_t glyph_folder[] = {0x00, 0x70, 0x8F, 0x81, 0x81, 0x81, 0xFF, 0x00};
static const uint8_t glyph_gear[] = {0x18, 0x7E, 0x66, 0xC3, 0xC3, 0x66, 0x7E, 0x18};
static const uint8_t glyph_clock[] = {0x3C, 0x42, 0x91, 0x91, 0x9D, 0x81, 0x42, 0x3C};
static const uint8_t glyph_star[] = {0x10, 0x10, 0x38, 0xFE, 0x7C, 0x38, 0x6C, 0x44};

static const launcher_app_t apps[] = {
    {glyph_calc, "Calc"},     {glyph_chart, "Stats"}, {glyph_folder, "Files"},
    {glyph_gear, "Settings"}, {glyph_clock, "Clock"}, {glyph_star, "Favorites"},
};

static const char *const keys[] = {"7", "8", "9", "/", "4", "5", "6", "*", "1", "2", "3", "-", "C", "0", "=", "+"};
static const int sidebar[] = {SIDEBAR_WIDTH, UI_FILL};
static const int mixed[] = {UI_AUTO, UI_FILL, FIXED_WIDTH};

static uint8_t tab;

static struct {
  long value, entry;
  char operation;
  bool typing;
} calc;

static void launcher(void)
{
  ui_columns(LAUNCHER_COLUMNS, NULL);
  for (size_t i = 0; i < ARRAY_LEN(apps); i++) {
    ui_height(TILE_HEIGHT);
    if (ui_icon_button(apps[i].glyph, apps[i].name)) ui_toast(ui_fmt("%s would start now.", apps[i].name));
  }
  ui_columns(1, NULL);
}

static void panels(void)
{
  uint8_t battery = boot_GetBatteryStatus();

  ui_columns(ARRAY_LEN(sidebar), sidebar);
  ui_panel_begin("Battery");
  ui_progress(battery, BATTERY_FULL);
  ui_caption(ui_fmt("Level %u of %u", battery, BATTERY_FULL));
  ui_panel_end();
  ui_next_style(&style_card);
  ui_panel_begin("Panels");
  ui_text("Panels size themselves to their content, take any style and nest.");
  ui_panel_begin(NULL);
  ui_columns(ARRAY_LEN(mixed), mixed);
  ui_label("Auto");
  ui_button("Fill");
  ui_label("48 px");
  ui_panel_end();
  ui_panel_end();
  ui_columns(1, NULL);
}

static long apply(long left, char operation, long right)
{
  switch (operation) {
  case '+': return left + right;
  case '-': return left - right;
  case '*': return left * right;
  case '/': return right ? left / right : 0;
  default: return right;
  }
}

static void press(char key)
{
  if (key >= '0' && key <= '9') {
    if (!calc.typing) calc.entry = 0;
    if (calc.entry < ENTRY_LIMIT) calc.entry = calc.entry * DECIMAL + (key - '0');
    calc.typing = true;
    return;
  }
  if (key == 'C') {
    calc.value = calc.entry = 0;
    calc.operation = 0;
    calc.typing = false;
    return;
  }
  if (calc.typing) calc.value = apply(calc.value, calc.operation, calc.entry);
  calc.operation = key == '=' ? 0 : key;
  calc.entry = calc.value;
  calc.typing = false;
}

static void keypad(void)
{
  ui_next_style(&style_display);
  ui_label(ui_fmt("%ld", calc.entry));
  ui_columns(KEYPAD_COLUMNS, NULL);
  for (size_t i = 0; i < ARRAY_LEN(keys); i++) {
    char key = keys[i][0];
    ui_height(KEY_HEIGHT);
    if (key < '0' || key > '9') ui_next_style(&style_flat);
    if (ui_button(keys[i])) press(key);
  }
  ui_columns(1, NULL);
}

void layout_screen(void)
{
  ui_tabs(&tab, tab_names, TAB_COUNT);
  if (tab == TAB_LAUNCHER) launcher();
  if (tab == TAB_PANELS) panels();
  if (tab == TAB_KEYPAD) keypad();
}
