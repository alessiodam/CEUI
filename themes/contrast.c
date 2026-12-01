#define UI_PALETTE                                                                                                     \
  [UI_BG] = UI_RGB(0, 0, 0), [UI_SURFACE] = UI_RGB(0, 0, 0), [UI_RAISED] = UI_RGB(36, 36, 36),                         \
  [UI_LINE] = UI_RGB(255, 255, 255), [UI_MUTED] = UI_RGB(210, 210, 210), [UI_TEXT] = UI_RGB(255, 255, 255),            \
  [UI_ACCENT] = UI_RGB(255, 221, 0), [UI_ON_ACCENT] = UI_RGB(0, 0, 0), [UI_DANGER] = UI_RGB(255, 90, 90),              \
  [UI_OK] = UI_RGB(0, 255, 120), [UI_SHADE] = UI_RGB(0, 0, 0), [UI_DIM_BG] = UI_RGB(0, 0, 0),                          \
  [UI_DIM_SURFACE] = UI_RGB(0, 0, 0), [UI_DIM_TEXT] = UI_RGB(130, 130, 130)

#define UI_STYLE_BUTTON                                                                                                \
  UI_DEFAULT_BUTTON, .border = UI_BORDER(2, UI_ALL), .c[UI_NORMAL] = {UI_BG, UI_TEXT, UI_LINE, UI_LINE},               \
                                                     .c[UI_DISABLED] = {UI_BG, UI_DIM_TEXT, UI_DIM_TEXT, UI_DIM_TEXT}
#define UI_STYLE_INPUT UI_DEFAULT_INPUT, .border = UI_BORDER(2, UI_ALL)
#define UI_STYLE_CHOICE UI_DEFAULT_CHOICE, .border = UI_BORDER(2, UI_ALL)
#define UI_STYLE_SELECT UI_DEFAULT_SELECT, .border = UI_BORDER(2, UI_ALL)
#define UI_STYLE_LIST UI_DEFAULT_LIST, .border = UI_BORDER(2, UI_ALL)
#define UI_STYLE_PANEL UI_DEFAULT_PANEL, .border = UI_BORDER(2, UI_ALL)
#define UI_STYLE_MODAL UI_DEFAULT_MODAL, .border = UI_BORDER(2, UI_ALL), .shadow = 0
#define UI_STYLE_MENU UI_DEFAULT_MENU, .border = UI_BORDER(2, UI_ALL), .shadow = 0
#define UI_STYLE_TRACK                                                                                                 \
  UI_DEFAULT_TRACK, .c[UI_NORMAL] = {UI_RAISED, 0, UI_LINE, UI_LINE}, .border = UI_BORDER(1, UI_ALL)
#define UI_STYLE_ROW UI_DEFAULT_ROW, .c[UI_ON] = {UI_RAISED, UI_TEXT, 0, 0}

#define UI_DIMMED UI_DEFAULT_DIMMED, [UI_LINE] = UI_DIM_TEXT

#include "default.c"
