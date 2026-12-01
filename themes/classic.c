#define UI_PALETTE                                                                                                     \
  [UI_BG] = UI_RGB(192, 192, 192), [UI_SURFACE] = UI_RGB(255, 255, 255), [UI_RAISED] = UI_RGB(212, 208, 200),          \
  [UI_LINE] = UI_RGB(128, 128, 128), [UI_MUTED] = UI_RGB(80, 80, 80), [UI_TEXT] = UI_RGB(0, 0, 0),                     \
  [UI_ACCENT] = UI_RGB(0, 0, 128), [UI_ON_ACCENT] = UI_RGB(255, 255, 255), [UI_DANGER] = UI_RGB(170, 0, 0),            \
  [UI_OK] = UI_RGB(0, 128, 0), [UI_SHADE] = UI_RGB(64, 64, 64), [UI_DIM_BG] = UI_RGB(120, 120, 120),                   \
  [UI_DIM_SURFACE] = UI_RGB(150, 150, 150), [UI_DIM_TEXT] = UI_RGB(60, 60, 60)

#define CLASSIC_RAISED .border = UI_BORDER(2, UI_ALL), .radius = 0
#define CLASSIC_SUNKEN(bg)                                                                                             \
  .c[UI_NORMAL] = {bg, UI_TEXT, UI_LINE, UI_SURFACE}, .border = UI_BORDER(2, UI_ALL), .radius = 0

#define UI_STYLE_TITLEBAR UI_DEFAULT_TITLEBAR, .c[UI_NORMAL] = {UI_ACCENT, UI_ON_ACCENT, 0, 0}, .border = 0
#define UI_STYLE_SOFTKEY                                                                                               \
  UI_DEFAULT_SOFTKEY, CLASSIC_RAISED, .c[UI_NORMAL] = {UI_RAISED, UI_TEXT, UI_SURFACE, UI_LINE},                       \
                                      .c[UI_ACTIVE] = {UI_RAISED, UI_TEXT, UI_LINE, UI_SURFACE}
#define UI_STYLE_BUTTON                                                                                                \
  UI_DEFAULT_BUTTON, CLASSIC_RAISED, .c[UI_NORMAL] = {UI_RAISED, UI_TEXT, UI_SURFACE, UI_LINE},                        \
                                     .c[UI_FOCUS] = {UI_RAISED, UI_TEXT, UI_TEXT, UI_TEXT},                            \
                                     .c[UI_ACTIVE] = {UI_RAISED, UI_TEXT, UI_LINE, UI_SURFACE},                        \
                                     .c[UI_DISABLED] = {UI_RAISED, UI_LINE, UI_SURFACE, UI_LINE},                      \
                                     .text = UI_ALIGN_CENTER | UI_RING
#define UI_STYLE_PANEL UI_DEFAULT_PANEL, CLASSIC_RAISED, .c[UI_NORMAL] = {UI_RAISED, 0, UI_SURFACE, UI_LINE}
#define UI_STYLE_MODAL UI_DEFAULT_MODAL, CLASSIC_RAISED, .c[UI_NORMAL] = {UI_RAISED, UI_TEXT, UI_SURFACE, UI_SHADE}
#define UI_STYLE_MENU UI_DEFAULT_MENU, CLASSIC_RAISED, .c[UI_NORMAL] = {UI_RAISED, UI_TEXT, UI_SURFACE, UI_SHADE}
#define UI_STYLE_INPUT UI_DEFAULT_INPUT, CLASSIC_SUNKEN(UI_SURFACE), .c[UI_FOCUS] = {0, 0, UI_LINE, UI_SURFACE}
#define UI_STYLE_CHOICE UI_DEFAULT_CHOICE, CLASSIC_SUNKEN(UI_SURFACE), .c[UI_FOCUS] = {0, UI_TEXT, UI_LINE, UI_SURFACE}
#define UI_STYLE_SELECT UI_DEFAULT_SELECT, CLASSIC_SUNKEN(UI_SURFACE), .c[UI_FOCUS] = {0, UI_TEXT, UI_LINE, UI_SURFACE}
#define UI_STYLE_CHECK                                                                                                 \
  UI_DEFAULT_CHECK, CLASSIC_SUNKEN(UI_SURFACE), .c[UI_FOCUS] = {0, 0, UI_LINE, UI_SURFACE},                            \
                                                .c[UI_ON] = {UI_SURFACE, UI_TEXT, UI_LINE, UI_SURFACE}
#define UI_STYLE_RADIO UI_STYLE_CHECK, .radius = 3, .border = UI_BORDER(1, UI_ALL), .glyph = ui_glyph_dot
#define UI_STYLE_LIST UI_DEFAULT_LIST, CLASSIC_SUNKEN(UI_SURFACE)
#define UI_STYLE_THUMB UI_DEFAULT_THUMB, CLASSIC_RAISED, .c[UI_NORMAL] = {UI_RAISED, 0, UI_SURFACE, UI_LINE}
#define UI_STYLE_SCROLLBAR                                                                                             \
  UI_DEFAULT_SCROLLBAR, .c[UI_NORMAL] = {UI_BG, 0, 0, 0}, .c[UI_ON] = {UI_LINE, 0, 0, 0}, .radius = 0
#define UI_STYLE_TAB                                                                                                   \
  UI_DEFAULT_TAB, .c[UI_ON] = {UI_RAISED, UI_TEXT, UI_SURFACE, UI_LINE},                                               \
                  .c[UI_FOCUS] = {UI_RAISED, UI_ACCENT, UI_SURFACE, UI_LINE},                                          \
                  .border = UI_BORDER(1, UI_TOP | UI_LEFT | UI_RIGHT)

#include "default.c"
