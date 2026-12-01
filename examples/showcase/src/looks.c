#include "screens.h"
#include "theme.h"

#define CHANNEL_MAX 31
#define CHANNEL_STEP 1
#define PREVIEW_DONE 60
#define PREVIEW_TOTAL 100

static const ui_style_t *const button_styles[] = {&style_flat, &style_outline, &style_bevel, &style_pill};
static const char *const style_names[] = {"Flat", "Outline", "Bevel", "Pill"};

static ui_scroll_t scroll;
static bool preview_check = true;

static void colors(void)
{
  ui_heading("Colors");
  if (ui_toggle("Dark mode", &theme_dark)) theme_apply();
  if (ui_choice("Accent", &theme_accent, accent_names, ACCENT_COUNT)) theme_apply();
  if (theme_accent == ACCENT_CUSTOM) {
    bool changed = ui_slider("Red", &custom_red, 0, CHANNEL_MAX, CHANNEL_STEP);
    changed |= ui_slider("Green", &custom_green, 0, CHANNEL_MAX, CHANNEL_STEP);
    changed |= ui_slider("Blue", &custom_blue, 0, CHANNEL_MAX, CHANNEL_STEP);
    if (changed) theme_apply();
  }
  ui_caption("Colors live in palette slots, so changing one redraws nothing.");
}

static void preview(void)
{
  ui_heading("Preview");
  ui_check("Check box", &preview_check);
  ui_progress(PREVIEW_DONE, PREVIEW_TOTAL);
  ui_next_style(&style_gold);
  if (ui_button("Gold")) ui_toast("Gold is a palette slot this program added to the theme.");
}

static void button_looks(void)
{
  ui_heading("Button styles");
  ui_columns(ARRAY_LEN(button_styles), NULL);
  for (size_t i = 0; i < ARRAY_LEN(button_styles); i++) {
    ui_next_style(button_styles[i]);
    if (ui_button(style_names[i])) ui_toast(ui_fmt("%s is one style record, drawn by the same code.", style_names[i]));
  }
  ui_columns(1, NULL);
}

void looks_screen(void)
{
  ui_scroll_begin(&scroll, UI_FILL);
  colors();
  preview();
  button_looks();
  ui_scroll_end();
}
