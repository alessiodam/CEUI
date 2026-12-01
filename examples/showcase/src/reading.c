#include "screens.h"
#include "theme.h"

static const char *const article[] = {
    "The TI-84 Plus CE runs an eZ80 processor at 48 MHz. Programs get about 154 KB of RAM to work in, and 3 MB of "
    "flash holds archived variables and apps.",
    "Its screen is 320 by 240 pixels. Most programs draw with 8 bits per pixel through a palette of 256 colors, which "
    "leaves half of the video memory free for a second buffer.\nCEUI draws into that buffer and copies only the parts "
    "of the screen that changed.",
    "Text wraps at spaces. A line break in the string starts a new line, and a word is split only when it is wider "
    "than the whole line, like this one: ABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.",
    "Use the arrow keys to scroll this page, and press clear to go back.",
};

static ui_scroll_t page;
static bool large;

void reading_screen(void)
{
  ui_toggle("Large text", &large);
  ui_separator();
  ui_scroll_begin(&page, UI_FILL);
  ui_heading("The calculator");
  ui_caption("A short tour of the hardware");
  for (size_t i = 0; i < ARRAY_LEN(article); i++) {
    if (large) ui_next_style(&style_large);
    ui_text(article[i]);
  }
  ui_next_style(&style_quote);
  ui_text("Quotes, notes and warnings are text with another style: a border on one side and a muted color.");
  ui_next_style(&style_center);
  ui_text("Centered text wraps too, and every line is centered on its own.");
  ui_label("A label stays on one line and ends with an ellipsis when the line is too short to hold all of it");
  ui_caption(ui_fmt("Scrolled %d of %d pixels", page.y, page.content));
  ui_scroll_end();
}
