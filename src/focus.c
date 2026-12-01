#include "internal.h"

#define CROSS_WEIGHT 2

static void shorten(ui__short_t *out, const ui_rect_t *rect)
{
  out->x = (int16_t)rect->x;
  out->y = (int16_t)rect->y;
  out->w = (int16_t)rect->w;
  out->h = (int16_t)rect->h;
}

static ui_rect_t expand(const ui__short_t *rect) { return (ui_rect_t){rect->x, rect->y, rect->w, rect->h}; }

static void scroll_into_view(ui__box_t *box, const ui_rect_t *rect)
{
  ui__scroll_rec_t *record = &ui__s.scrolls[box->scroll];
  int view_top = record->view.y, view_bottom = record->view.y + record->view.h, delta = 0;
  if (rect->y < view_top || rect->h > record->view.h) delta = rect->y - view_top;
  else if (rect->y + rect->h > view_bottom) delta = rect->y + rect->h - view_bottom;
  if (!delta) return;
  record->scroll->y += delta;
  ui__request_frame();
}

bool ui__focusable(unsigned id, const ui_rect_t *rect)
{
  ui__box_t *box = ui__box();
  ui__s.last_focused = false;
  if (box->kind == UI__ROW || !ui__s.enabled) return false;
  if (ui__s.focus_here || ui__s.focus_next) {
    if (ui__s.focus != id) {
      ui__s.focus = id;
      ui__s.focus_moved = true;
      ui__request_frame();
    }
    ui__s.focus_set = true;
    ui__s.focus_here = ui__s.focus_next = false;
  }
  if (ui__s.focusable_count < UI_FOCUSABLES) {
    ui__focusable_t *entry = ui__s.focusable_count ? ui__s.last_focusable + 1 : ui__s.focusables;
    ui__s.focusable_count++;
    ui__s.last_focusable = entry;
    ui_rect_t view = ui__intersect(rect, &box->clip);
    shorten(&entry->rect, rect);
    shorten(&entry->view, &view);
    entry->id = id;
    entry->scroll = box->scroll;
    entry->layer = box->layer;
    entry->takes = 0;
  }
  for (ui__box_t *each = ui__s.boxes; each <= box; each++) each->focusables = true;
  bool focused = id == ui__s.focus;
  if (focused) {
    ui__s.focus_rect = *rect;
    if (ui__s.focus_moved && box->scroll >= 0) scroll_into_view(box, rect);
  }
  ui__s.last_focused = focused;
  return focused;
}

void ui__takes(uint8_t keys)
{
  if (ui__s.focusable_count) ui__s.last_focusable->takes = keys;
}

static const ui__focusable_t *find(unsigned id, uint8_t layer)
{
  for (const ui__focusable_t *entry = ui__s.focusables; ui__s.focusable_count && entry <= ui__s.last_focusable; entry++)
    if (entry->id == id && entry->layer == layer) return entry;
  return NULL;
}

static const ui__focusable_t *first(uint8_t layer)
{
  for (const ui__focusable_t *entry = ui__s.focusables; ui__s.focusable_count && entry <= ui__s.last_focusable; entry++)
    if (entry->layer == layer && entry->view.w > 0 && entry->view.h > 0) return entry;
  return NULL;
}

typedef struct {
  int lo, hi, cross, span;
} span_t;

static span_t project(const ui_rect_t *rect, uint8_t key)
{
  bool vertical = key == sk_Up || key == sk_Down, forward = key == sk_Down || key == sk_Right;
  int start = vertical ? rect->y : rect->x, size = vertical ? rect->h : rect->w;
  span_t span = {forward ? start : -(start + size), forward ? start + size : -start, vertical ? rect->x : rect->y,
                 vertical ? rect->w : rect->h};
  return span;
}

static bool score(const ui_rect_t *from_rect, const ui_rect_t *to_rect, uint8_t key, int *primary, int *secondary)
{
  span_t from = project(from_rect, key), to = project(to_rect, key);
  if (2 * to.lo < from.lo + from.hi || to.hi <= from.hi) return false;
  int along = to.lo - from.hi, start = from.cross > to.cross ? from.cross : to.cross;
  int end = from.cross + from.span < to.cross + to.span ? from.cross + from.span : to.cross + to.span;
  int centers = 2 * from.cross + from.span - 2 * to.cross - to.span;
  *primary = (along > 0 ? along : 0) + CROSS_WEIGHT * (start > end ? start - end : 0);
  *secondary = centers < 0 ? -centers : centers;
  return true;
}

static const ui__focusable_t *best(const ui__focusable_t *from, uint8_t key)
{
  const ui__focusable_t *found = NULL;
  int found_primary = 0, found_secondary = 0;
  for (const ui__focusable_t *entry = ui__s.focusables; ui__s.focusable_count && entry <= ui__s.last_focusable;
       entry++) {
    int primary, secondary;
    if (entry == from || entry->layer != from->layer || entry->view.w <= 0 || entry->view.h <= 0) continue;
    ui_rect_t from_rect = expand(&from->rect), to_view = expand(&entry->view);
    if (!score(&from_rect, &to_view, key, &primary, &secondary)) continue;
    if (found && (primary > found_primary || (primary == found_primary && secondary >= found_secondary))) continue;
    found = entry;
    found_primary = primary;
    found_secondary = secondary;
  }
  return found;
}

static bool scroll_by_row(int8_t index, uint8_t key)
{
  if (index < 0 || (key != sk_Up && key != sk_Down)) return false;
  ui__scroll_rec_t *record = &ui__s.scrolls[index];
  int y = record->scroll->y + (key == sk_Down ? ui_metrics.row : -ui_metrics.row);
  if (y > record->max) y = record->max;
  if (y < 0) y = 0;
  if (y == record->scroll->y) return false;
  record->scroll->y = y;
  return true;
}

static void move_focus(unsigned id)
{
  ui__s.focus = id;
  ui__s.focus_moved = true;
}

bool ui__navigate(void)
{
  uint8_t key = ui__s.key;
  if (key != sk_Up && key != sk_Down && key != sk_Left && key != sk_Right) return false;
  const ui__focusable_t *from = find(ui__s.focus, ui__s.layers);
  if (from && (from->takes & (1 << (key - 1)))) return false;
  if (!from) {
    const ui__focusable_t *start = first(ui__s.layers);
    if (!start) return false;
    move_focus(start->id);
  } else {
    const ui__focusable_t *to = best(from, key);
    if ((!to || to->scroll != from->scroll) && scroll_by_row(from->scroll, key)) to = NULL;
    else if (!to) return false;
    if (to) move_focus(to->id);
  }
  ui__s.key = 0;
  return true;
}

void ui__settle_focus(void)
{
  uint8_t layers = ui__s.layers > UI_LAYERS ? UI_LAYERS : ui__s.layers;
  if (layers != ui__s.top_layer) {
    if (layers > ui__s.top_layer) {
      ui__s.saved_focus[ui__s.top_layer] = ui__s.focus;
      ui__s.focus = 0;
    } else if (!ui__s.focus_set) {
      ui__s.focus = ui__s.saved_focus[layers];
      ui__s.focus_moved = true;
    }
    ui__request_frame();
  }
  if (find(ui__s.focus, layers)) return;
  const ui__focusable_t *start = first(layers);
  unsigned id = start ? start->id : 0;
  if (id == ui__s.focus) return;
  move_focus(id);
  ui__request_frame();
}
