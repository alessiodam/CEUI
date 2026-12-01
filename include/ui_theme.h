#ifndef UI_THEME_H
#define UI_THEME_H

#include <graphx.h>
#include <stdint.h>

#ifndef UI_SLOTS
#define UI_SLOTS 16
#endif
#ifndef UI_FONTS
#define UI_FONTS 4
#endif

#define UI_PALETTE_BASE (256 - UI_SLOTS)
#define UI_NONE 0xFF
#define UI_GLYPH_SIZE 8

#define UI_BORDER(width, sides) ((uint8_t)((width) << 4 | (sides)))
#define UI_PAD(x, y) ((uint8_t)((x) << 4 | (y)))
#define UI_SHADOW(dx, dy) ((uint8_t)((dx) << 4 | (dy)))
#define UI_FONT(n) ((n) << 2)
#define UI_RGB(r, g, b) gfx_RGBTo1555(r, g, b)

enum { UI_NORMAL, UI_FOCUS, UI_ACTIVE, UI_DISABLED, UI_ON, UI_STATES };

enum {
  UI_BG = 1,
  UI_SURFACE,
  UI_RAISED,
  UI_LINE,
  UI_MUTED,
  UI_TEXT,
  UI_ACCENT,
  UI_ON_ACCENT,
  UI_DANGER,
  UI_OK,
  UI_SHADE,
  UI_DIM_BG,
  UI_DIM_SURFACE,
  UI_DIM_TEXT,
  UI_ROLES
};

enum { UI_TOP = 1, UI_BOTTOM = 2, UI_LEFT = 4, UI_RIGHT = 8, UI_ALL = 15 };
enum { UI_ALIGN_LEFT = 0, UI_ALIGN_CENTER = 1, UI_ALIGN_RIGHT = 2, UI_ALIGN_MASK = 3, UI_FONT_MASK = 12, UI_RING = 16 };

typedef struct {
  uint8_t bg, fg, hi, lo;
} ui_colors_t;

typedef struct {
  ui_colors_t c[UI_STATES];
  uint8_t border;
  uint8_t radius;
  uint8_t pad;
  uint8_t shadow;
  uint8_t shade;
  uint8_t text;
  const uint8_t *glyph;
} ui_style_t;

typedef struct {
  const uint8_t *data;
  const uint8_t *spacing;
  uint8_t scale;
  uint8_t monospace;
} ui_font_t;

typedef struct {
  int margin, gap, row, label, titlebar, softkeys, scrollbar, modal;
} ui_metrics_t;

extern const ui_style_t ui_style_screen, ui_style_titlebar, ui_style_softkey, ui_style_panel, ui_style_modal;
extern const ui_style_t ui_style_menu, ui_style_menu_item, ui_style_toast, ui_style_heading, ui_style_text;
extern const ui_style_t ui_style_caption, ui_style_separator, ui_style_button, ui_style_check, ui_style_radio;
extern const ui_style_t ui_style_toggle, ui_style_knob, ui_style_choice, ui_style_select, ui_style_track;
extern const ui_style_t ui_style_fill, ui_style_thumb, ui_style_input, ui_style_list, ui_style_row;
extern const ui_style_t ui_style_header, ui_style_scrollbar, ui_style_tab;

extern const ui_font_t ui_fonts[UI_FONTS];
extern const ui_metrics_t ui_metrics;
extern const uint16_t ui_palette_default[UI_ROLES];
extern const uint8_t ui_dimmed[UI_ROLES];

extern const uint8_t ui_glyph_check[UI_GLYPH_SIZE], ui_glyph_dot[UI_GLYPH_SIZE], ui_glyph_left[UI_GLYPH_SIZE];
extern const uint8_t ui_glyph_right[UI_GLYPH_SIZE], ui_glyph_down[UI_GLYPH_SIZE];

#endif
