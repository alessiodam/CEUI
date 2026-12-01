#include <string.h>
#include "internal.h"

#define BOX_EXTRA 2
#define TRACK_H 4
#define THUMB_W 6
#define PROGRESS_H 8
#define SPIN_DOTS 3
#define SPIN_SIZE 4
#define SPIN_MS 160
#define DECIMAL 10
#define TOGGLE_RATIO 2

typedef struct {
  const ui_style_t *style;
  ui_rect_t rect;
  bool focused, active;
} control_t;

static control_t control(const ui_style_t *part, unsigned id, int natural_w, int h)
{
  control_t c;
  c.style = ui__style(part);
  c.rect = ui__place(natural_w, h);
  c.focused = ui__focusable(id, &c.rect);
  c.active = c.focused && ui__active(id);
  return c;
}

static int row_h(void)
{
  int h = ui__text_h(ui__font_of(&ui_style_text)) + BOX_EXTRA;
  return ui_metrics.row > h ? ui_metrics.row : h;
}

static uint8_t switch_state(bool focused, bool on)
{
  if (!ui__s.enabled) return UI_DISABLED;
  return on ? UI_ON : focused ? UI_FOCUS : UI_NORMAL;
}

static uint8_t label_state(void) { return ui__s.enabled ? ui__box()->state : UI_DISABLED; }

static bool mark(const char *label, const ui_style_t *part, unsigned id, bool *on, bool set)
{
  uint8_t font = ui__font_of(&ui_style_text);
  int size = ui__text_h(font) + BOX_EXTRA,
      text_w = label && ui__auto_column() ? ui__width(label, strlen(label), font) : 0;
  control_t c = control(part, id, size + ui_metrics.gap + text_w, row_h());
  bool hit = c.active && ui__pressed(id);
  if (hit) *on = set ? true : !*on;
  ui_rect_t box = {c.rect.x, c.rect.y + (c.rect.h - size) / 2, size, size};
  uint8_t state = switch_state(c.focused, *on);
  ui__frame_ring(&box, c.style, state, c.focused);
  if (*on) {
    int offset = (size - UI_GLYPH_SIZE) / 2;
    ui__glyph(box.x + offset, box.y + offset, c.style->glyph, ui__fg(c.style, state), 1);
  }
  if (label) {
    int x = box.x + size + ui_metrics.gap;
    ui__draw_label(&(ui_rect_t){x, c.rect.y, c.rect.x + c.rect.w - x, c.rect.h}, label, font,
                   ui__fg(&ui_style_text, label_state()), UI_ALIGN_LEFT);
  }
  ui__s.last_focused = c.focused;
  return hit;
}

bool ui_check(const char *label, bool *on) { return mark(label, &ui_style_check, ui__id(&on, sizeof on), on, false); }

bool ui_radio(const char *label, uint8_t *value, uint8_t option)
{
  unsigned id = ui__hash(ui__id(&value, sizeof value), &option, sizeof option);
  bool on = *value == option, hit = mark(label, &ui_style_radio, id, &on, true);
  if (hit) *value = option;
  return hit;
}

bool ui_toggle(const char *label, bool *on)
{
  unsigned id = ui__id(&on, sizeof on);
  control_t c = control(&ui_style_toggle, id, ui__box()->width, row_h());
  bool hit = c.active && ui__pressed(id);
  if (hit) *on = !*on;
  ui_rect_t row = c.rect;
  ui__labeled(label, &row, label_state());
  int h = ui__text_h(ui__font_of(&ui_style_text)) + BOX_EXTRA, w = TOGGLE_RATIO * h;
  ui_rect_t track = {row.x + row.w - w, row.y + (row.h - h) / 2, w, h};
  ui__frame_ring(&track, c.style, switch_state(c.focused, *on), c.focused);
  int knob = h - BOX_EXTRA;
  ui__frame(&(ui_rect_t){*on ? track.x + w - knob - 1 : track.x + 1, track.y + 1, knob, knob}, &ui_style_knob,
            ui__s.enabled ? UI_NORMAL : UI_DISABLED);
  ui__s.last_focused = c.focused;
  return hit;
}

static void value_field(control_t *c, const char *label, const char *text, const uint8_t *left, const uint8_t *right,
                        uint8_t state, uint8_t align)
{
  ui_rect_t row = c->rect;
  ui__labeled(label, &row, label_state());
  ui__frame(&row, c->style, state);
  ui_rect_t inner = ui__inset(&row, c->style);
  uint8_t fg = ui__fg(c->style, state), font = ui__font_of(c->style);
  int glyph_y = inner.y + (inner.h - UI_GLYPH_SIZE) / 2;
  if (left) {
    ui__glyph(inner.x, glyph_y, left, fg, 1);
    inner.x += UI_GLYPH_SIZE;
    inner.w -= UI_GLYPH_SIZE;
  }
  if (right) {
    inner.w -= UI_GLYPH_SIZE;
    ui__glyph(inner.x + inner.w, glyph_y, right, fg, 1);
  }
  ui__draw_label(&inner, text, font, fg, align);
}

static int field_h(const ui_style_t *style)
{
  int h = ui__text_h(ui__font_of(style)) + 2 * ui__pad_y(style);
  return h > row_h() ? h : row_h();
}

bool ui_choice(const char *label, uint8_t *value, const char *const *options, uint8_t count)
{
  unsigned id = ui__id(&value, sizeof value);
  control_t c = control(&ui_style_choice, id, ui__box()->width, field_h(&ui_style_choice));
  uint8_t before = *value;
  ui__takes(UI__TAKE_SIDES);
  if (c.active && count) {
    if (ui__take(sk_Left)) *value = (uint8_t)((*value + count - 1) % count);
    if (ui__take(sk_Right)) *value = (uint8_t)((*value + 1) % count);
  }
  if (*value >= count) *value = 0;
  value_field(&c, label, count ? options[*value] : "", ui_glyph_left, ui_glyph_right,
              ui__state(c.focused, false, false), c.style->text & UI_ALIGN_MASK);
  ui__s.last_focused = c.focused;
  return *value != before;
}

bool ui_select(const char *label, uint8_t *value, const char *const *options, uint8_t count)
{
  unsigned id = ui__id(&value, sizeof value);
  control_t c = control(&ui_style_select, id, ui__box()->width, field_h(&ui_style_select));
  uint8_t before = *value;
  if (c.active && count && ui__pressed(id)) ui__s.menu_id = id;
  if (*value >= count) *value = 0;
  bool open = ui__s.menu_id == id;
  value_field(&c, label, count ? options[*value] : "", NULL, c.style->glyph, ui__state(c.focused, open, false),
              c.style->text & UI_ALIGN_MASK);
  if (open) {
    int picked = ui_menu(&open, options, count);
    if (picked >= 0) *value = (uint8_t)picked;
    if (!open) ui__s.menu_id = 0;
  }
  ui__s.last_focused = c.focused;
  return *value != before;
}

bool ui_slider(const char *label, int *value, int min, int max, int step)
{
  unsigned id = ui__id(&value, sizeof value);
  control_t c = control(&ui_style_thumb, id, ui__box()->width, row_h());
  int before = *value;
  ui__takes(UI__TAKE_SIDES);
  if (c.active) {
    if (ui__take(sk_Left)) *value -= step;
    if (ui__take(sk_Right)) *value += step;
  }
  if (*value < min) *value = min;
  if (*value > max) *value = max;
  ui_rect_t row = c.rect;
  ui__labeled(label, &row, label_state());
  uint8_t state = ui__s.enabled ? UI_NORMAL : UI_DISABLED;
  int travel = row.w - THUMB_W, x = max > min ? (int)((long)travel * (*value - min) / (max - min)) : 0;
  ui_rect_t track = {row.x, row.y + (row.h - TRACK_H) / 2, row.w, TRACK_H};
  ui__frame(&track, &ui_style_track, state);
  ui__frame(&(ui_rect_t){track.x, track.y, x + THUMB_W / 2, TRACK_H}, &ui_style_fill, state);
  ui__frame(&(ui_rect_t){row.x + x, row.y + 1, THUMB_W, row.h - 2}, c.style, ui__state(c.focused, false, false));
  ui__s.last_focused = c.focused;
  return *value != before;
}

static int limit(int min, int max)
{
  int low = min < 0 ? -min : min, high = max < 0 ? -max : max;
  return low > high ? low : high;
}

static void type_digit(int *value, int digit, int min, int max)
{
  int next = ui__s.cursor ? *value * DECIMAL + (*value < 0 ? -digit : digit) : digit;
  if (next > limit(min, max) || next < -limit(min, max)) return;
  *value = next;
  ui__s.cursor++;
}

bool ui_number(const char *label, int *value, int min, int max)
{
  unsigned id = ui__id(&value, sizeof value);
  control_t c = control(&ui_style_input, id, ui__box()->width, field_h(&ui_style_input));
  int before = *value;
  ui__takes(UI__TAKE_SIDES);
  if (c.focused && ui__s.edit_id != id) {
    ui__s.edit_id = id;
    ui__s.edit_value = value;
    ui__s.edit_min = min;
    ui__s.edit_max = max;
    ui__s.cursor = 0;
  }
  if (c.active) {
    uint8_t key = ui__s.key;
    char typed = ui__key_char(key, UI__MODE_NUMBER);
    if (typed >= '0' && typed <= '9') {
      ui__take(key);
      type_digit(value, typed - '0', min, max);
    } else if (ui__take(sk_Del)) {
      *value /= DECIMAL;
      if (ui__s.cursor) ui__s.cursor--;
    } else if (min < 0 && ui__take(sk_Chs)) {
      *value = -*value;
    } else if (ui__take(sk_Left) || ui__take(sk_Right)) {
      *value += key == sk_Left ? -1 : 1;
      ui__s.cursor = 0;
    } else if (ui__take(sk_Enter)) {
      ui__s.cursor = 0;
      if (*value < min) *value = min;
      if (*value > max) *value = max;
    }
    if (!ui__s.cursor) {
      if (*value < min) *value = min;
      if (*value > max) *value = max;
    }
  }
  value_field(&c, label, ui_fmt("%d", *value), ui_glyph_left, ui_glyph_right,
              ui__state(c.focused, c.focused && ui__s.cursor, false), UI_ALIGN_CENTER);
  ui__s.last_focused = c.focused;
  return *value != before;
}

void ui_progress(unsigned long done, unsigned long total)
{
  ui_rect_t rect = ui__place(ui__box()->width, PROGRESS_H);
  uint8_t state = ui__s.enabled ? UI_NORMAL : UI_DISABLED;
  if (done > total) done = total;
  int w = total ? (int)((unsigned long)rect.w * done / total) : 0;
  ui__frame(&rect, &ui_style_track, state);
  ui__frame(&(ui_rect_t){rect.x, rect.y, w, rect.h}, &ui_style_fill, state);
}

void ui_spinner(void)
{
  int h = ui__text_h(ui__font_of(&ui_style_text));
  ui_rect_t rect = ui__place(SPIN_DOTS * (SPIN_SIZE + ui_metrics.gap), h);
  int phase = (int)(ui_ms() / SPIN_MS % SPIN_DOTS);
  for (int i = 0; i < SPIN_DOTS; i++) {
    ui_rect_t dot = {rect.x + i * (SPIN_SIZE + ui_metrics.gap), rect.y + (h - SPIN_SIZE) / 2, SPIN_SIZE, SPIN_SIZE};
    ui__frame(&dot, i == phase ? &ui_style_fill : &ui_style_track, UI_NORMAL);
  }
  ui_wake(SPIN_MS);
}
