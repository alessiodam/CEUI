#include <string.h>
#include "internal.h"

void ui_list_begin(ui_list_t *list, int count, int row_h, int h)
{
  const ui_style_t *style = ui__style(&ui_style_list);
  ui__box_t *parent = ui__box();
  ui_rect_t cell = ui__cell(parent->width);
  cell.h = h == UI_FILL ? ui__remaining() : h;
  unsigned id = ui__hash(parent->id, &list, sizeof list);
  if (row_h < 1) row_h = 1;
  ui__frame(&cell, style, UI_NORMAL);
  bool focused = ui__focusable(id, &cell);
  ui_rect_t inner = ui__inset(&cell, style);
  int rows = inner.h / row_h > 0 ? inner.h / row_h : 1, result = -1;
  if (list->selected >= count) list->selected = count - 1;
  if (list->selected < 0) list->selected = 0;
  if (focused && ui__active(id) && count) {
    if (list->selected > 0 && ui__take(sk_Up)) list->selected--;
    if (list->selected < count - 1 && ui__take(sk_Down)) list->selected++;
    if (ui__take(sk_Left)) list->selected = list->selected > rows ? list->selected - rows : 0;
    if (ui__take(sk_Right)) list->selected = list->selected + rows < count ? list->selected + rows : count - 1;
    if (ui__pressed(id)) result = list->selected;
  }
  ui__takes(UI__TAKE_SIDES | (list->selected > 0 ? UI__TAKE_UP : 0) | (list->selected + 1 < count ? UI__TAKE_DOWN : 0));
  if (list->selected < list->top) list->top = list->selected;
  if (list->selected >= list->top + rows) list->top = list->selected - rows + 1;
  if (list->top > count - rows) list->top = count - rows;
  if (list->top < 0) list->top = 0;

  ui__box_t *box = ui__push(UI__LIST, &cell, id);
  box->owner = list;
  box->style = style;
  box->focused = focused;
  box->count = count;
  box->item_h = row_h;
  box->index = list->top - 1;
  box->result = result;
  box->left = inner.x;
  box->width = inner.w - (count > rows ? ui_metrics.scrollbar : 0);
  box->y = box->top = inner.y;
  box->bottom = inner.y + inner.h;
  box->clip = ui__intersect(&parent->clip, &inner);
  uint8_t fg = ui__resolve(style, UI_NORMAL, 1);
  if (fg) box->fg = fg;
  ui__clip(&box->clip);
}

bool ui_list_next(ui_list_t *list, int *index)
{
  ui__box_t *box = ui__box();
  if (box->kind == UI__ROW) {
    ui__pop();
    box = ui__box();
  }
  if (box->kind != UI__LIST || box->owner != list) return false;
  box->index++;
  int slot = box->index - list->top;
  if (box->index >= box->count || slot * box->item_h >= box->bottom - box->top) return false;
  ui_rect_t rect = {box->left, box->top + slot * box->item_h, box->width, box->item_h};
  bool selected = box->index == list->selected;
  uint8_t state = selected ? (box->focused ? UI_FOCUS : UI_ON) : UI_NORMAL;
  if (selected && box->focused) ui__s.focus_rect = rect;
  ui__frame_ring(&rect, &ui_style_row, state, false);
  int number = box->index;
  ui__box_t *row = ui__push(UI__ROW, &rect, ui__hash(box->id, &number, sizeof number));
  ui_rect_t inner = ui__inset(&rect, &ui_style_row);
  row->left = inner.x;
  row->width = inner.w;
  row->y = row->top = inner.y;
  row->bottom = inner.y + inner.h;
  row->state = state;
  uint8_t fg = ui__resolve(&ui_style_row, state, 1);
  if (fg) row->fg = fg;
  row->columns = box->columns;
  memcpy(row->widths, box->widths, sizeof row->widths);
  *index = number;
  return true;
}

int ui_list_end(ui_list_t *list)
{
  ui__box_t *box = ui__box();
  if (box->kind == UI__ROW) {
    ui__pop();
    box = ui__box();
  }
  if (box->kind != UI__LIST || box->owner != list) return -1;
  ui_rect_t cell = box->rect, inner = ui__inset(&cell, box->style);
  int result = box->result;
  ui__scrollbar(&inner, list->top * box->item_h, box->count * box->item_h, box->focused);
  ui__pop();
  ui__commit(&cell, cell.h);
  return result;
}

void ui_header(const char *const *labels, const int *widths, uint8_t count)
{
  const ui_style_t *style = ui__style(&ui_style_header);
  uint8_t font = ui__font_of(style), fg = ui__fg(style, UI_NORMAL);
  int h = ui__text_h(font) + 2 * ui__pad_y(style);
  ui_rect_t rect = ui__place(ui__box()->width, h);
  ui__frame(&rect, style, UI_NORMAL);
  ui_rect_t inner = ui__inset(&rect, style);
  ui__box_t *box = ui__push(UI__PANEL, &inner, ui__box()->id);
  ui__set_columns(box, count, widths);
  for (uint8_t i = 0; i < count; i++) {
    ui_rect_t cell = ui__cell(ui__width(labels[i], strlen(labels[i]), font));
    cell.h = inner.h;
    ui__draw_label(&cell, labels[i], font, fg, UI_ALIGN_LEFT);
    ui__commit(&cell, cell.h);
  }
  ui__pop();
}

bool ui_tabs(uint8_t *active, const char *const *labels, uint8_t count)
{
  const ui_style_t *style = ui__style(&ui_style_tab);
  unsigned id = ui__id(&active, sizeof active);
  uint8_t font = ui__font_of(style), before = *active;
  int pad_x = ui__pad_x(style), h = ui__text_h(font) + 2 * ui__pad_y(style);
  ui_rect_t rect = ui__place(ui__box()->width, h);
  bool focused = ui__focusable(id, &rect);
  ui__takes(UI__TAKE_SIDES);
  if (focused && ui__active(id) && count) {
    if (ui__take(sk_Left) && *active > 0) (*active)--;
    if (ui__take(sk_Right) && *active + 1 < count) (*active)++;
  }
  if (*active >= count) *active = 0;
  int x = rect.x;
  for (uint8_t i = 0; i < count; i++) {
    int w = ui__width(labels[i], strlen(labels[i]), font) + 2 * pad_x;
    uint8_t state = i == *active ? (focused ? UI_FOCUS : UI_ON) : ui__s.enabled ? UI_NORMAL : UI_DISABLED;
    ui_rect_t tab = {x, rect.y, w, h};
    ui__frame_ring(&tab, style, state, false);
    ui_rect_t inner = ui__inset(&tab, style);
    ui__draw_label(&inner, labels[i], font, ui__fg(style, state), UI_ALIGN_CENTER);
    x += w;
  }
  ui__s.last_focused = focused;
  return *active != before;
}
