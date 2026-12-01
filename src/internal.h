#ifndef UI_INTERNAL_H
#define UI_INTERNAL_H

#include <stdarg.h>
#include <ui.h>

#ifndef UI_COMMANDS
#define UI_COMMANDS 3072
#endif
#ifndef UI_OVERLAY_COMMANDS
#define UI_OVERLAY_COMMANDS 1024
#endif
#ifndef UI_FOCUSABLES
#define UI_FOCUSABLES 48
#endif
#ifndef UI_DEPTH
#define UI_DEPTH 8
#endif
#ifndef UI_COLUMNS
#define UI_COLUMNS 8
#endif
#ifndef UI_LAYERS
#define UI_LAYERS 4
#endif
#ifndef UI_SCROLLS
#define UI_SCROLLS 8
#endif
#ifndef UI_FMT_SLOTS
#define UI_FMT_SLOTS 4
#endif
#ifndef UI_FMT_SIZE
#define UI_FMT_SIZE 64
#endif
#ifndef UI_TOAST_MS
#define UI_TOAST_MS 2000
#endif
#ifndef UI_TOAST_SIZE
#define UI_TOAST_SIZE 48
#endif
#ifndef UI_REPEAT_DELAY_MS
#define UI_REPEAT_DELAY_MS 400
#endif
#ifndef UI_REPEAT_MS
#define UI_REPEAT_MS 60
#endif

#define UI_SCREEN_W 320
#define UI_SCREEN_H 240
#define UI_TILE_W 64
#define UI_TILE_H 16
#define UI_TILES_X (UI_SCREEN_W / UI_TILE_W)
#define UI_TILES_Y (UI_SCREEN_H / UI_TILE_H)
#define UI_TILES (UI_TILES_X * UI_TILES_Y)
#define UI_TEXT_MAX 80
#define UI_FONT_HEIGHT 8
#define UI_MAX_RERUNS 6

enum {
  UI__TAKE_DOWN = 1,
  UI__TAKE_LEFT = 2,
  UI__TAKE_RIGHT = 4,
  UI__TAKE_UP = 8,
  UI__TAKE_SIDES = 6,
  UI__TAKE_ALL = 15
};
enum { UI__MODE_UPPER, UI__MODE_LOWER, UI__MODE_NUMBER, UI__MODES };
enum { UI__ROOT, UI__PANEL, UI__SCROLL, UI__LIST, UI__ROW, UI__OVERLAY };

typedef struct ui__cmd ui__cmd_t;
typedef void (*ui__drawer_t)(const ui__cmd_t *head, const ui_rect_t *clip, bool dim);

struct ui__cmd {
  ui__drawer_t draw;
  uint8_t size, whole;
  int x, y, w, h;
};

typedef struct {
  uint8_t bg, hi, lo, border, radius, shadow, shade, ring, unused;
} ui__look_t;

typedef struct {
  ui_rect_t rect;
  ui_rect_t clip;
  int left, width, top, y, bottom;
  int row_x, row_y, row_h;
  int widths[UI_COLUMNS];
  uint8_t columns, column;
  uint8_t kind, state, fg, layer;
  int8_t scroll;
  bool focusables, focused;
  uint8_t children;
  unsigned id;
  int frame;
  const ui_style_t *style;
  void *owner;
  int count, item_h, index, result;
} ui__box_t;

typedef struct {
  int16_t x, y, w, h;
} ui__short_t;

typedef struct {
  ui__short_t rect, view;
  unsigned id;
  int8_t scroll;
  uint8_t layer, takes;
} ui__focusable_t;

typedef struct {
  ui_scroll_t *scroll;
  ui_rect_t view;
  int max;
} ui__scroll_rec_t;

typedef struct {
  ui__box_t boxes[UI_DEPTH];
  ui__box_t *top;
  uint8_t depth;
  uint8_t base[2][UI_COMMANDS];
  uint8_t over[2][UI_OVERLAY_COMMANDS];
  uint8_t *base_now, *base_old, *over_now, *over_old;
  int base_now_used, base_old_used, over_now_used, over_old_used;
  uint8_t commits;
  bool was_dim;
  int split, was_split;
  void (*toast_hook)(void);
  void (*spread_hook)(const uint8_t *buffer, int used);
  bool overlay, overflow, full, dim, quit, in_frame, rerun, enabled;
  ui_rect_t clip;
  uint8_t dirty[UI_TILES];
  ui__focusable_t focusables[UI_FOCUSABLES];
  ui__focusable_t *last_focusable;
  uint8_t focusable_count;
  ui__scroll_rec_t scrolls[UI_SCROLLS];
  uint8_t scroll_count;
  unsigned focus;
  ui_rect_t focus_rect;
  bool focus_here, focus_next, focus_moved, focus_set;
  unsigned saved_focus[UI_LAYERS + 1];
  ui_rect_t anchor[UI_LAYERS + 1];
  int layer_h[UI_LAYERS + 1];
  uint8_t layers, top_layer, lost;
  uint8_t key, event, reruns;
  int next_h;
  bool has_next_id;
  int next_id;
  const ui_style_t *next_style;
  bool last_focused;
  bool wake;
  unsigned long wake_at;
  char toast[UI_TOAST_SIZE];
  unsigned long toast_until;
  char fmt[UI_FMT_SLOTS][UI_FMT_SIZE];
  uint8_t fmt_slot;
  uint8_t font;
  unsigned edit_id;
  int cursor;
  uint8_t mode;
  int *edit_value;
  int edit_min, edit_max;
  unsigned menu_id;
} ui__state_t;

extern ui__state_t ui__s;

void ui__request_frame(void);
bool ui__take(uint8_t key);
bool ui__active(unsigned id);
unsigned ui__hash(unsigned seed, const void *data, size_t size);
unsigned ui__id(const void *key, size_t size);
const ui_style_t *ui__style(const ui_style_t *part);
uint8_t ui__state(bool focused, bool active, bool on);

ui__box_t *ui__box(void);
ui__box_t *ui__push(uint8_t kind, const ui_rect_t *rect, unsigned id);
void ui__pop(void);
ui_rect_t ui__cell(int natural_w);
void ui__commit(const ui_rect_t *cell, int h);
ui_rect_t ui__place(int natural_w, int natural_h);
int ui__remaining(void);
void ui__flush_row(ui__box_t *box);
void ui__scrollbar(const ui_rect_t *area, int offset, int content, bool focused);
void ui__set_columns(ui__box_t *box, uint8_t count, const int *widths);
ui_rect_t ui__inset(const ui_rect_t *rect, const ui_style_t *style);
int ui__pad_x(const ui_style_t *style);
int ui__pad_y(const ui_style_t *style);
ui_rect_t ui__intersect(const ui_rect_t *a, const ui_rect_t *b);
bool ui__empty(const ui_rect_t *rect);

bool ui__focusable(unsigned id, const ui_rect_t *rect);
void ui__takes(uint8_t keys);
bool ui__navigate(void);
bool ui__auto_column(void);
void ui__settle_focus(void);

uint8_t ui__resolve(const ui_style_t *style, uint8_t state, uint8_t field);
void ui__frame(const ui_rect_t *rect, const ui_style_t *style, uint8_t state);
void ui__frame_ring(const ui_rect_t *rect, const ui_style_t *style, uint8_t state, bool ring);
int ui__frame_at(const ui_rect_t *rect, const ui_style_t *style, uint8_t state);
void ui__patch_height(int offset, int h);
void ui__fill(const ui_rect_t *rect, uint8_t slot);
void ui__glyph(int x, int y, const uint8_t *glyph, uint8_t slot, uint8_t scale);
void ui__text_at(int x, int y, const char *text, size_t length, uint8_t slot, uint8_t font);
void ui__text_sized(int x, int y, const char *text, size_t length, uint8_t slot, uint8_t font, int w);
void ui__sprite(int x, int y, const gfx_sprite_t *sprite, uint8_t scale);
void ui__canvas_cmd(const ui_rect_t *rect, ui_draw_fn draw, void *context, unsigned version);
void ui__clip(const ui_rect_t *rect);
void ui__spread(const uint8_t *buffer, int used);
void ui__render(void);
void ui__render_init(void);
void ui__text_setup(void);
uint8_t ui__index(uint8_t slot, bool dim);
void ui__draw_frame(const ui__cmd_t *head, const ui_rect_t *clip, bool dim);
void ui__draw_text(const ui__cmd_t *head, const ui_rect_t *clip, bool dim);
void ui__draw_glyph(const ui__cmd_t *head, const ui_rect_t *clip, bool dim);
void ui__draw_sprite(const ui__cmd_t *head, const ui_rect_t *clip, bool dim);
void ui__draw_canvas(const ui__cmd_t *head, const ui_rect_t *clip, bool dim);

void ui__font(uint8_t font);
uint8_t ui__font_of(const ui_style_t *style);
int ui__text_h(uint8_t font);
int ui__width(const char *text, size_t length, uint8_t font);
size_t ui__break(const char *text, int width, uint8_t font, int *used);
int ui__lines(const char *text, int width, uint8_t font);
int ui__wrap(const ui_rect_t *area, const char *text, uint8_t font, uint8_t slot, uint8_t align);
size_t ui__next_line(const char *text, size_t length);
char ui__clean(char c);
void ui__draw_label(const ui_rect_t *rect, const char *text, uint8_t font, uint8_t slot, uint8_t align);
size_t ui__format(char *out, size_t size, const char *format, va_list args);

void ui__input_init(void);
void ui__input_exit(void);
uint8_t ui__poll(void);
void ui__latch(void);
char ui__key_char(uint8_t key, uint8_t mode);

void ui__text_widget(const char *text, const ui_style_t *part, bool wrap);
uint8_t ui__fg(const ui_style_t *style, uint8_t state);
bool ui__pressed(unsigned id);
int ui__labeled(const char *label, ui_rect_t *row, uint8_t state);

#endif
