#include <string.h>
#include "internal.h"

#define CARET_W 1
#define SECRET '*'
#define MAX_LINES 64

static const char mode_names[UI__MODES][2] = {"A", "a", "1"};

typedef struct {
  int16_t start[MAX_LINES], length[MAX_LINES];
  int count, cursor_line;
} lines_t;

static void begin_edit(unsigned id, const char *text, uint8_t mode)
{
  if (ui__s.edit_id == id) return;
  ui__s.edit_id = id;
  ui__s.edit_value = NULL;
  ui__s.cursor = (int)strlen(text);
  ui__s.mode = mode;
}

static bool insert(char *text, size_t size, char c)
{
  size_t length = strlen(text);
  if (length + 1 >= size) return false;
  memmove(text + ui__s.cursor + 1, text + ui__s.cursor, length - (size_t)ui__s.cursor + 1);
  text[ui__s.cursor++] = c;
  return true;
}

static bool edit(char *text, size_t size, bool numeric, bool multiline)
{
  uint8_t key = ui__s.key;
  size_t length = strlen(text);
  if (!key) return false;
  if (key == sk_Alpha && !numeric) {
    ui__take(key);
    ui__s.mode = (uint8_t)((ui__s.mode + 1) % UI__MODES);
    return false;
  }
  if (key == sk_Left && ui__s.cursor > 0) {
    ui__take(key);
    ui__s.cursor--;
    return false;
  }
  if (key == sk_Right && ui__s.cursor < (int)length) {
    ui__take(key);
    ui__s.cursor++;
    return false;
  }
  if (key == sk_Del) {
    ui__take(key);
    if (!ui__s.cursor) return false;
    memmove(text + ui__s.cursor - 1, text + ui__s.cursor, length - (size_t)ui__s.cursor + 1);
    ui__s.cursor--;
    return true;
  }
  if (key == sk_Clear && length) {
    ui__take(key);
    text[0] = '\0';
    ui__s.cursor = 0;
    return true;
  }
  if (multiline && key == sk_Enter) {
    ui__take(key);
    return insert(text, size, '\n');
  }
  char c = ui__key_char(key, numeric ? UI__MODE_NUMBER : ui__s.mode);
  if (!c) return false;
  ui__take(key);
  return insert(text, size, c);
}

static int fit_start(const char *shown, int cursor, int room, uint8_t font)
{
  int start = 0;
  while (start < cursor && ui__width(shown + start, (size_t)(cursor - start), font) > room) start++;
  return start;
}

bool ui_input(const char *label, char *text, size_t size, uint8_t flags)
{
  const ui_style_t *style = ui__style(&ui_style_input);
  unsigned id = ui__id(&text, sizeof text);
  uint8_t font = ui__font_of(style);
  int h = ui__text_h(font) + 2 * ui__pad_y(style);
  if (h < ui_metrics.row) h = ui_metrics.row;
  ui_rect_t row = ui__place(ui__box()->width, h);
  bool focused = ui__focusable(id, &row), submitted = false;
  ui__takes(UI__TAKE_SIDES);
  bool numeric = flags & UI_INPUT_NUMERIC;
  if (focused)
    begin_edit(id, text, numeric ? UI__MODE_NUMBER : flags & UI_INPUT_UPPER ? UI__MODE_UPPER : UI__MODE_LOWER);
  if (focused && ui__active(id)) {
    if (ui__take(sk_Enter)) {
      submitted = true;
      ui__s.focus_next = true;
    } else {
      edit(text, size, numeric, false);
    }
  }
  if (focused && ui__s.cursor > (int)strlen(text)) ui__s.cursor = (int)strlen(text);
  ui__labeled(label, &row, ui__s.enabled ? ui__box()->state : UI_DISABLED);
  uint8_t state = ui__state(focused, false, false), fg = ui__fg(style, state);
  ui__frame(&row, style, state);
  ui_rect_t inner = ui__inset(&row, style);

  char shown[UI_TEXT_MAX + 1];
  size_t length = strlen(text);
  if (length > UI_TEXT_MAX) length = UI_TEXT_MAX;
  for (size_t i = 0; i < length; i++) shown[i] = flags & UI_INPUT_SECRET ? SECRET : text[i];
  shown[length] = '\0';

  int cursor = focused ? ui__s.cursor : (int)length;
  if (cursor > (int)length) cursor = (int)length;
  int mode_w = focused ? ui__width(mode_names[ui__s.mode], 1, font) + ui_metrics.gap : 0;
  int room = inner.w - mode_w - CARET_W;
  int start = fit_start(shown, cursor, room, font);
  size_t count = 0;
  while (start + (int)count < (int)length && ui__width(shown + start, count + 1, font) <= room) count++;
  int text_y = inner.y + (inner.h - ui__text_h(font)) / 2;
  ui__text_at(inner.x, text_y, shown + start, count, fg, font);
  if (focused) {
    int caret = inner.x + ui__width(shown + start, (size_t)(cursor - start), font);
    ui__fill(&(ui_rect_t){caret, text_y, CARET_W, ui__text_h(font)}, fg);
    ui__text_at(inner.x + inner.w - mode_w + ui_metrics.gap, text_y, mode_names[ui__s.mode], 1,
                ui__fg(&ui_style_caption, UI_NORMAL), font);
  }
  ui__s.last_focused = focused;
  return submitted;
}

static void layout(const char *text, int width, uint8_t font, int cursor, lines_t *lines)
{
  size_t at = 0;
  int used;
  lines->count = 0;
  lines->cursor_line = 0;
  for (;;) {
    size_t length = ui__break(text + at, width, font, &used), next = at + ui__next_line(text + at, length);
    if (lines->count < MAX_LINES) {
      lines->start[lines->count] = (int16_t)at;
      lines->length[lines->count] = (int16_t)length;
      if (cursor >= (int)at && (cursor < (int)next || !text[next])) lines->cursor_line = lines->count;
      lines->count++;
    }
    if (!text[next]) {
      if (next > at + length && text[next - 1] == '\n' && lines->count < MAX_LINES) {
        lines->start[lines->count] = (int16_t)next;
        lines->length[lines->count] = 0;
        if (cursor >= (int)next) lines->cursor_line = lines->count;
        lines->count++;
      }
      return;
    }
    at = next;
  }
}

static int nearest(const char *line, int length, int x, uint8_t font)
{
  int best = 0;
  while (best < length && ui__width(line, (size_t)best + 1, font) <= x) best++;
  return best;
}

static bool move_line(const char *text, lines_t *lines, int direction, uint8_t font)
{
  int line = lines->cursor_line, target = line + direction;
  if (target < 0 || target >= lines->count) return false;
  int x = ui__width(text + lines->start[line], (size_t)(ui__s.cursor - lines->start[line]), font);
  ui__s.cursor = lines->start[target] + nearest(text + lines->start[target], lines->length[target], x, font);
  return true;
}

bool ui_textarea(char *text, size_t size, ui_scroll_t *scroll, int h)
{
  const ui_style_t *style = ui__style(&ui_style_input);
  unsigned id = ui__id(&text, sizeof text);
  uint8_t font = ui__font_of(style);
  int line_h = ui__text_h(font);
  ui_rect_t rect = ui__place(ui__box()->width, h);
  bool focused = ui__focusable(id, &rect), changed = false;
  if (focused) begin_edit(id, text, UI__MODE_LOWER);
  ui_rect_t inner = ui__inset(&rect, style);
  inner.w -= ui_metrics.scrollbar + CARET_W;
  static lines_t lines;
  int cursor = focused ? ui__s.cursor : 0;
  layout(text, inner.w, font, cursor, &lines);
  if (focused && ui__active(id)) {
    if (ui__s.key == sk_Up && move_line(text, &lines, -1, font)) ui__take(sk_Up);
    else if (ui__s.key == sk_Down && move_line(text, &lines, 1, font)) ui__take(sk_Down);
    else changed = edit(text, size, false, true);
    cursor = ui__s.cursor;
    layout(text, inner.w, font, cursor, &lines);
  }
  ui__takes(UI__TAKE_SIDES | (lines.cursor_line > 0 ? UI__TAKE_UP : 0) |
            (lines.cursor_line + 1 < lines.count ? UI__TAKE_DOWN : 0));
  int content = lines.count * line_h, caret_y = lines.cursor_line * line_h;
  if (focused) {
    if (caret_y < scroll->y) scroll->y = caret_y;
    if (caret_y + line_h > scroll->y + inner.h) scroll->y = caret_y + line_h - inner.h;
  }
  int max = content > inner.h ? content - inner.h : 0;
  if (scroll->y > max) scroll->y = max;
  if (scroll->y < 0) scroll->y = 0;
  scroll->content = content;

  uint8_t state = ui__state(focused, false, false), fg = ui__fg(style, state);
  ui__frame(&rect, style, state);
  ui_rect_t saved = ui__s.clip;
  ui_rect_t area = {inner.x, inner.y, inner.w + CARET_W, inner.h}, visible = ui__intersect(&saved, &area);
  ui__clip(&visible);
  for (int i = 0; i < lines.count; i++) {
    int y = inner.y + i * line_h - scroll->y;
    if (y + line_h <= inner.y || y >= inner.y + inner.h) continue;
    ui__text_at(inner.x, y, text + lines.start[i], (size_t)lines.length[i], fg, font);
    if (focused && i == lines.cursor_line) {
      int x = inner.x + ui__width(text + lines.start[i], (size_t)(cursor - lines.start[i]), font);
      ui__fill(&(ui_rect_t){x, y, CARET_W, line_h}, fg);
    }
  }
  ui__clip(&saved);
  ui__scrollbar(&(ui_rect_t){inner.x, inner.y, inner.w + CARET_W + ui_metrics.scrollbar, inner.h}, scroll->y, content,
                focused);
  ui__s.last_focused = focused;
  return changed;
}
