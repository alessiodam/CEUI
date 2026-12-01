#include <ui.h>
#include <themes/default.h>
#include "theme.h"

#define UI_STYLE_TITLEBAR UI_DEFAULT_TITLEBAR, .c[UI_NORMAL] = {.bg = UI_ACCENT, .fg = UI_ON_ACCENT}
#define UI_STYLE_BUTTON UI_DEFAULT_BUTTON, .radius = 2, .shadow = UI_SHADOW(0, 1), .shade = UI_SHADE
#define UI_STYLE_INPUT UI_DEFAULT_INPUT, .border = UI_BORDER(1, UI_BOTTOM), .radius = 0
#define UI_STYLE_ROW                                                                                                   \
  UI_DEFAULT_ROW, .border = UI_BORDER(3, UI_LEFT), .c[UI_FOCUS] = {.bg = UI_RAISED, .hi = UI_ACCENT, .lo = UI_ACCENT}
#define UI_STYLE_CAPTION UI_DEFAULT_CAPTION, .c[UI_FOCUS] = {0, UI_MUTED, 0, 0}
#include <themes/default.c>

#define CHANNEL_SHIFT 3
#define CUSTOM_RED_START 16
#define CUSTOM_GREEN_START 8
#define CUSTOM_BLUE_START 24

const char *const accent_names[ACCENT_COUNT] = {"Blue", "Green", "Orange", "Pink", "Custom"};

static const uint16_t light[SLOT_COUNT] = {
    [UI_BG] = UI_RGB(246, 246, 248),        [UI_SURFACE] = UI_RGB(255, 255, 255),
    [UI_RAISED] = UI_RGB(232, 234, 240),    [UI_LINE] = UI_RGB(208, 210, 218),
    [UI_MUTED] = UI_RGB(110, 114, 128),     [UI_TEXT] = UI_RGB(24, 26, 32),
    [UI_ON_ACCENT] = UI_RGB(255, 255, 255), [UI_DANGER] = UI_RGB(200, 40, 40),
    [UI_OK] = UI_RGB(30, 140, 70),          [UI_SHADE] = UI_RGB(190, 192, 200),
    [UI_DIM_BG] = UI_RGB(150, 150, 154),    [UI_DIM_SURFACE] = UI_RGB(160, 160, 164),
    [UI_DIM_TEXT] = UI_RGB(90, 90, 96),     [SLOT_GOLD] = UI_RGB(212, 160, 23),
};

static const uint16_t dark[SLOT_COUNT] = {
    [UI_BG] = UI_RGB(18, 18, 24),           [UI_SURFACE] = UI_RGB(30, 31, 40),  [UI_RAISED] = UI_RGB(44, 46, 58),
    [UI_LINE] = UI_RGB(64, 66, 82),         [UI_MUTED] = UI_RGB(140, 144, 160), [UI_TEXT] = UI_RGB(232, 232, 240),
    [UI_ON_ACCENT] = UI_RGB(255, 255, 255), [UI_DANGER] = UI_RGB(240, 90, 90),  [UI_OK] = UI_RGB(80, 200, 120),
    [UI_SHADE] = UI_RGB(8, 8, 12),          [UI_DIM_BG] = UI_RGB(10, 10, 14),   [UI_DIM_SURFACE] = UI_RGB(16, 16, 22),
    [UI_DIM_TEXT] = UI_RGB(110, 110, 120),  [SLOT_GOLD] = UI_RGB(230, 180, 40),
};

static const uint16_t accents[ACCENT_CUSTOM] = {
    UI_RGB(60, 110, 230),
    UI_RGB(40, 160, 90),
    UI_RGB(230, 120, 30),
    UI_RGB(220, 70, 140),
};

const ui_style_t style_primary = {UI_DEFAULT_BUTTON, .radius = 2, .text = UI_ALIGN_CENTER | UI_RING,
                                  .c[UI_NORMAL] = {UI_ACCENT, UI_ON_ACCENT, UI_ACCENT, UI_ACCENT},
                                  .c[UI_FOCUS] = {.hi = UI_TEXT, .lo = UI_TEXT}};

const ui_style_t style_danger = {UI_DEFAULT_BUTTON, .radius = 2, .text = UI_ALIGN_CENTER | UI_RING,
                                 .c[UI_NORMAL] = {UI_DANGER, UI_ON_ACCENT, UI_DANGER, UI_DANGER},
                                 .c[UI_FOCUS] = {.hi = UI_TEXT, .lo = UI_TEXT}};

const ui_style_t style_card = {UI_DEFAULT_PANEL, .radius = 3, .shadow = UI_SHADOW(2, 2), .shade = UI_SHADE,
                               .c[UI_NORMAL] = {.bg = UI_SURFACE, .hi = UI_LINE, .lo = UI_LINE}};

const ui_style_t style_large = {UI_DEFAULT_TEXT, .text = UI_FONT(1)};

const ui_style_t style_quote = {UI_DEFAULT_TEXT, .border = UI_BORDER(2, UI_LEFT), .pad = UI_PAD(6, 0),
                                .c[UI_NORMAL] = {.fg = UI_MUTED, .hi = UI_ACCENT, .lo = UI_ACCENT}};

const ui_style_t style_center = {UI_DEFAULT_TEXT, .text = UI_ALIGN_CENTER};

const ui_style_t style_number = {UI_DEFAULT_TEXT, .text = UI_ALIGN_RIGHT | UI_FONT(2)};

const ui_style_t style_display = {UI_DEFAULT_INPUT, .border = UI_BORDER(1, UI_ALL), .pad = UI_PAD(4, 4),
                                  .text = UI_ALIGN_RIGHT | UI_FONT(1)};

const ui_style_t style_flat = {UI_DEFAULT_BUTTON, .border = 0, .radius = 0,
                               .c[UI_NORMAL] = {.bg = UI_RAISED, .fg = UI_TEXT},
                               .c[UI_FOCUS] = {.bg = UI_ACCENT, .fg = UI_ON_ACCENT}};

const ui_style_t style_outline = {UI_DEFAULT_BUTTON, .border = UI_BORDER(1, UI_ALL), .radius = 0,
                                  .c[UI_NORMAL] = {UI_NONE, UI_TEXT, UI_TEXT, UI_TEXT},
                                  .c[UI_FOCUS] = {.fg = UI_ACCENT, .hi = UI_ACCENT, .lo = UI_ACCENT}};

const ui_style_t style_bevel = {UI_DEFAULT_BUTTON,
                                .border = UI_BORDER(2, UI_ALL),
                                .radius = 0,
                                .text = UI_ALIGN_CENTER | UI_RING,
                                .c[UI_NORMAL] = {UI_RAISED, UI_TEXT, UI_SURFACE, UI_MUTED},
                                .c[UI_FOCUS] = {.hi = UI_TEXT, .lo = UI_TEXT},
                                .c[UI_ACTIVE] = {.hi = UI_MUTED, .lo = UI_SURFACE}};

const ui_style_t style_pill = {UI_DEFAULT_BUTTON, .radius = 3, .pad = UI_PAD(10, 3),
                               .c[UI_NORMAL] = {UI_RAISED, UI_TEXT, UI_RAISED, UI_RAISED},
                               .c[UI_FOCUS] = {UI_ACCENT, UI_ON_ACCENT, UI_ACCENT, UI_ACCENT}};

const ui_style_t style_gold = {UI_DEFAULT_BUTTON, .c[UI_NORMAL] = {SLOT_GOLD, UI_TEXT, SLOT_GOLD, SLOT_GOLD},
                               .c[UI_FOCUS] = {.hi = UI_TEXT, .lo = UI_TEXT}};

bool theme_dark;
uint8_t theme_accent;
int custom_red = CUSTOM_RED_START;
int custom_green = CUSTOM_GREEN_START;
int custom_blue = CUSTOM_BLUE_START;

void theme_apply(void)
{
  ui_palette(theme_dark ? dark : light, SLOT_COUNT);
  if (theme_accent == ACCENT_CUSTOM)
    ui_set_color(UI_ACCENT,
                 UI_RGB(custom_red << CHANNEL_SHIFT, custom_green << CHANNEL_SHIFT, custom_blue << CHANNEL_SHIFT));
  else ui_set_color(UI_ACCENT, accents[theme_accent]);
}
