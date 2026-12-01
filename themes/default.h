#ifndef UI_THEMES_DEFAULT_H
#define UI_THEMES_DEFAULT_H

#include <ui_theme.h>

#define UI_DEFAULT_PALETTE                                                                                             \
  [UI_BG] = UI_RGB(244, 245, 247), [UI_SURFACE] = UI_RGB(255, 255, 255), [UI_RAISED] = UI_RGB(230, 233, 238),          \
  [UI_LINE] = UI_RGB(200, 204, 212), [UI_MUTED] = UI_RGB(100, 107, 120), [UI_TEXT] = UI_RGB(22, 25, 31),               \
  [UI_ACCENT] = UI_RGB(37, 99, 235), [UI_ON_ACCENT] = UI_RGB(255, 255, 255), [UI_DANGER] = UI_RGB(200, 40, 40),        \
  [UI_OK] = UI_RGB(22, 140, 70), [UI_SHADE] = UI_RGB(170, 175, 185), [UI_DIM_BG] = UI_RGB(140, 141, 145),              \
  [UI_DIM_SURFACE] = UI_RGB(150, 151, 155), [UI_DIM_TEXT] = UI_RGB(85, 86, 90)

#define UI_DEFAULT_DIMMED                                                                                              \
  [UI_BG] = UI_DIM_BG, [UI_SURFACE] = UI_DIM_SURFACE, [UI_RAISED] = UI_DIM_SURFACE, [UI_LINE] = UI_DIM_BG,             \
  [UI_MUTED] = UI_DIM_TEXT, [UI_TEXT] = UI_DIM_TEXT, [UI_ACCENT] = UI_DIM_TEXT, [UI_ON_ACCENT] = UI_DIM_SURFACE,       \
  [UI_DANGER] = UI_DIM_TEXT, [UI_OK] = UI_DIM_TEXT, [UI_SHADE] = UI_DIM_BG, [UI_DIM_BG] = UI_DIM_BG,                   \
  [UI_DIM_SURFACE] = UI_DIM_SURFACE, [UI_DIM_TEXT] = UI_DIM_TEXT

#define UI_DEFAULT_FONTS {NULL, NULL, 1, 0}, {NULL, NULL, 2, 0}, {NULL, NULL, 1, 8}, {NULL, NULL, 1, 0}

#define UI_DEFAULT_METRICS                                                                                             \
  .margin = 4, .gap = 3, .row = 14, .label = 92, .titlebar = 18, .softkeys = 18, .scrollbar = 4, .modal = 260

#define UI_DEFAULT_SCREEN .c[UI_NORMAL] = {UI_BG, UI_TEXT, 0, 0}

#define UI_DEFAULT_TITLEBAR                                                                                            \
  .c[UI_NORMAL] = {UI_SURFACE, UI_TEXT, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_BOTTOM), .pad = UI_PAD(4, 0)

#define UI_DEFAULT_SOFTKEY                                                                                             \
  .c[UI_NORMAL] = {UI_SURFACE, UI_TEXT, UI_LINE, UI_LINE}, .c[UI_ACTIVE] = {UI_ACCENT, UI_ON_ACCENT, 0, 0},            \
  .border = UI_BORDER(1, UI_TOP), .pad = UI_PAD(2, 0), .text = UI_ALIGN_CENTER

#define UI_DEFAULT_PANEL                                                                                               \
  .c[UI_NORMAL] = {UI_SURFACE, 0, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_ALL), .radius = 1, .pad = UI_PAD(4, 4)

#define UI_DEFAULT_MODAL                                                                                               \
  .c[UI_NORMAL] = {UI_SURFACE, UI_TEXT, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_ALL), .radius = 1,                \
  .pad = UI_PAD(6, 6), .shadow = UI_SHADOW(2, 2), .shade = UI_SHADE

#define UI_DEFAULT_MENU                                                                                                \
  .c[UI_NORMAL] = {UI_SURFACE, UI_TEXT, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_ALL), .pad = UI_PAD(1, 1),        \
  .shadow = UI_SHADOW(2, 2), .shade = UI_SHADE

#define UI_DEFAULT_MENU_ITEM .c[UI_FOCUS] = {UI_ACCENT, UI_ON_ACCENT, 0, 0}, .pad = UI_PAD(6, 2), .text = UI_ALIGN_LEFT

#define UI_DEFAULT_TOAST .c[UI_NORMAL] = {UI_TEXT, UI_BG, 0, 0}, .radius = 2, .pad = UI_PAD(8, 4)

#define UI_DEFAULT_HEADING                                                                                             \
  .c[UI_NORMAL] = {0, UI_MUTED, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_BOTTOM), .pad = UI_PAD(0, 1)

#define UI_DEFAULT_TEXT .text = UI_ALIGN_LEFT

#define UI_DEFAULT_CAPTION                                                                                             \
  .c[UI_NORMAL] = {0, UI_MUTED, 0, 0}, .c[UI_FOCUS] = {0, UI_ON_ACCENT, 0, 0}, .c[UI_DISABLED] = {0, UI_LINE, 0, 0}

#define UI_DEFAULT_SEPARATOR .c[UI_NORMAL] = {UI_LINE, 0, 0, 0}, .pad = UI_PAD(0, 2)

#define UI_DEFAULT_BUTTON                                                                                              \
  .c[UI_NORMAL] = {UI_RAISED, UI_TEXT, UI_LINE, UI_LINE},                                                              \
  .c[UI_FOCUS] = {UI_ACCENT, UI_ON_ACCENT, UI_ACCENT, UI_ACCENT}, .c[UI_ACTIVE] = {UI_TEXT, UI_BG, UI_TEXT, UI_TEXT},  \
  .c[UI_DISABLED] = {UI_BG, UI_LINE, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_ALL), .radius = 1,                   \
  .pad = UI_PAD(6, 3), .text = UI_ALIGN_CENTER

#define UI_DEFAULT_CHECK                                                                                               \
  .c[UI_NORMAL] = {UI_SURFACE, UI_ACCENT, UI_MUTED, UI_MUTED}, .c[UI_FOCUS] = {0, 0, UI_ACCENT, UI_ACCENT},            \
  .c[UI_ON] = {UI_ACCENT, UI_ON_ACCENT, UI_ACCENT, UI_ACCENT}, .c[UI_DISABLED] = {UI_BG, UI_LINE, UI_LINE, UI_LINE},   \
  .border = UI_BORDER(1, UI_ALL), .radius = 1, .text = UI_RING, .glyph = ui_glyph_check

#define UI_DEFAULT_RADIO UI_DEFAULT_CHECK, .radius = 3, .glyph = ui_glyph_dot

#define UI_DEFAULT_TOGGLE                                                                                              \
  .c[UI_NORMAL] = {UI_LINE, 0, UI_LINE, UI_LINE}, .c[UI_FOCUS] = {0, 0, UI_ACCENT, UI_ACCENT},                         \
  .c[UI_ON] = {UI_ACCENT, 0, UI_ACCENT, UI_ACCENT}, .c[UI_DISABLED] = {UI_RAISED, 0, UI_LINE, UI_LINE},                \
  .border = UI_BORDER(1, UI_ALL), .radius = 3, .text = UI_RING

#define UI_DEFAULT_KNOB .c[UI_NORMAL] = {UI_SURFACE, 0, UI_SHADE, UI_SHADE}, .border = UI_BORDER(1, UI_ALL), .radius = 3

#define UI_DEFAULT_CHOICE                                                                                              \
  .c[UI_NORMAL] = {UI_SURFACE, UI_TEXT, UI_LINE, UI_LINE}, .c[UI_FOCUS] = {0, UI_ACCENT, UI_ACCENT, UI_ACCENT},        \
  .c[UI_DISABLED] = {UI_BG, UI_LINE, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_ALL), .radius = 1,                   \
  .pad = UI_PAD(3, 2), .text = UI_ALIGN_CENTER | UI_RING

#define UI_DEFAULT_SELECT UI_DEFAULT_CHOICE, .text = UI_ALIGN_LEFT | UI_RING, .glyph = ui_glyph_down

#define UI_DEFAULT_TRACK .c[UI_NORMAL] = {UI_LINE, 0, 0, 0}, .c[UI_DISABLED] = {UI_RAISED, 0, 0, 0}, .radius = 1

#define UI_DEFAULT_FILL .c[UI_NORMAL] = {UI_ACCENT, 0, 0, 0}, .c[UI_DISABLED] = {UI_LINE, 0, 0, 0}, .radius = 1

#define UI_DEFAULT_THUMB                                                                                               \
  .c[UI_NORMAL] = {UI_SURFACE, 0, UI_MUTED, UI_MUTED}, .c[UI_FOCUS] = {UI_ACCENT, 0, UI_ACCENT, UI_ACCENT},            \
  .c[UI_DISABLED] = {UI_BG, 0, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_ALL), .radius = 1

#define UI_DEFAULT_INPUT                                                                                               \
  .c[UI_NORMAL] = {UI_SURFACE, UI_TEXT, UI_LINE, UI_LINE}, .c[UI_FOCUS] = {0, 0, UI_ACCENT, UI_ACCENT},                \
  .c[UI_DISABLED] = {UI_BG, UI_LINE, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_ALL), .radius = 1,                   \
  .pad = UI_PAD(3, 2), .text = UI_ALIGN_LEFT | UI_RING

#define UI_DEFAULT_LIST .c[UI_NORMAL] = {UI_SURFACE, UI_TEXT, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_ALL)

#define UI_DEFAULT_ROW                                                                                                 \
  .c[UI_FOCUS] = {UI_ACCENT, UI_ON_ACCENT, 0, 0}, .c[UI_ON] = {UI_RAISED, UI_TEXT, 0, 0}, .pad = UI_PAD(3, 1)

#define UI_DEFAULT_HEADER                                                                                              \
  .c[UI_NORMAL] = {UI_RAISED, UI_MUTED, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_ALL), .pad = UI_PAD(3, 1)

#define UI_DEFAULT_SCROLLBAR                                                                                           \
  .c[UI_NORMAL] = {UI_RAISED, 0, 0, 0}, .c[UI_ON] = {UI_LINE, 0, 0, 0}, .c[UI_FOCUS] = {UI_ACCENT, 0, 0, 0}, .radius = 1

#define UI_DEFAULT_TAB                                                                                                 \
  .c[UI_NORMAL] = {0, UI_MUTED, 0, 0}, .c[UI_ON] = {0, UI_TEXT, UI_TEXT, UI_TEXT},                                     \
  .c[UI_FOCUS] = {0, UI_ACCENT, UI_ACCENT, UI_ACCENT}, .border = UI_BORDER(2, UI_BOTTOM), .pad = UI_PAD(6, 3),         \
  .text = UI_ALIGN_CENTER

#endif
