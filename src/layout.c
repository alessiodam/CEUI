#include <string.h>
#include "internal.h"

#define BORDER_SHIFT 4
#define NIBBLE 15
#define THUMB_MIN 8
#define LATCH_EVERY 3

static const ui_rect_t screen = {0, 0, UI_SCREEN_W, UI_SCREEN_H};

ui_rect_t ui__intersect(const ui_rect_t *a, const ui_rect_t *b)
{
  int x0 = a->x > b->x ? a->x : b->x, y0 = a->y > b->y ? a->y : b->y;
  int x1 = a->x + a->w < b->x + b->w ? a->x + a->w : b->x + b->w;
  int y1 = a->y + a->h < b->y + b->h ? a->y + a->h : b->y + b->h;
  if (x1 < x0) x1 = x0;
  if (y1 < y0) y1 = y0;
  return (ui_rect_t){x0, y0, x1 - x0, y1 - y0};
}

bool ui__empty(const ui_rect_t *rect) { return rect->w <= 0 || rect->h <= 0; }

int ui__pad_x(const ui_style_t *style) { return (style->pad >> BORDER_SHIFT) + (style->border >> BORDER_SHIFT); }

int ui__pad_y(const ui_style_t *style) { return (style->pad & NIBBLE) + (style->border >> BORDER_SHIFT); }

ui_rect_t ui__inset(const ui_rect_t *rect, const ui_style_t *style)
{
  int x = ui__pad_x(style), y = ui__pad_y(style);
  return (ui_rect_t){rect->x + x, rect->y + y, rect->w - 2 * x, rect->h - 2 * y};
}

ui__box_t *ui__box(void) { return ui__s.top; }

ui__box_t *ui__push(uint8_t kind, const ui_rect_t *rect, unsigned id)
{
  ui__box_t *parent = ui__s.depth ? ui__box() : NULL;
  if (ui__s.depth == UI_DEPTH) {
    ui__s.lost++;
    return parent;
  }
  ui__box_t *box = parent ? parent + 1 : ui__s.boxes;
  ui__s.depth++;
  ui__s.top = box;
  memset(box, 0, sizeof *box);
  box->kind = kind;
  box->rect = *rect;
  box->left = rect->x;
  box->width = rect->w;
  box->y = box->top = rect->y;
  box->bottom = rect->y + rect->h;
  box->clip = parent ? parent->clip : screen;
  box->columns = 1;
  box->id = id;
  box->frame = -1;
  box->scroll = parent ? parent->scroll : -1;
  box->state = parent ? parent->state : UI_NORMAL;
  box->fg = parent ? parent->fg : 0;
  box->layer = parent ? parent->layer : 0;
  return box;
}

void ui__pop(void)
{
  if (ui__s.lost) {
    ui__s.lost--;
    return;
  }
  if (ui__s.depth <= 1) return;
  ui__box_t *child = ui__box();
  ui__s.depth--;
  ui__box_t *parent = child - 1;
  ui__s.top = parent;
  bool same_buffer = child->layer == parent->layer || (child->layer && parent->layer);
  ui__s.overlay = parent->layer > 0;
  if (memcmp(&child->clip, &parent->clip, sizeof child->clip) && same_buffer) ui__clip(&parent->clip);
  ui__s.clip = parent->clip;
}

void ui__flush_row(ui__box_t *box)
{
  if (!box->column) return;
  box->y = box->row_y + box->row_h + ui_metrics.gap;
  box->column = 0;
}

void ui__set_columns(ui__box_t *box, uint8_t count, const int *widths)
{
  ui__flush_row(box);
  if (count < 1) count = 1;
  if (count > UI_COLUMNS) count = UI_COLUMNS;
  box->columns = count;
  for (uint8_t i = 0; i < count; i++) box->widths[i] = widths ? widths[i] : UI_FILL;
}

bool ui__auto_column(void)
{
  ui__box_t *box = ui__box();
  return box->columns > 1 && box->widths[box->column] == UI_AUTO;
}

ui_rect_t ui__cell(int natural_w)
{
  ui__box_t *box = ui__box();
  if (box->columns <= 1) return (ui_rect_t){box->left, box->y, box->width, 0};
  if (!box->column) {
    box->row_x = box->left;
    box->row_y = box->y;
    box->row_h = 0;
  }
  int right = box->left + box->width, wanted = box->widths[box->column], w;
  if (wanted > 0) w = wanted;
  else if (wanted == UI_AUTO) w = natural_w;
  else {
    int reserved = ui_metrics.gap * (box->columns - box->column - 1), fills = 0;
    for (uint8_t i = box->column; i < box->columns; i++)
      if (box->widths[i] > 0) reserved += box->widths[i];
      else if (box->widths[i] < 0) fills++;
    w = (right - box->row_x - reserved) / fills;
  }
  if (w > right - box->row_x) w = right - box->row_x;
  if (w < 0) w = 0;
  return (ui_rect_t){box->row_x, box->row_y, w, 0};
}

void ui__commit(const ui_rect_t *cell, int h)
{
  ui__box_t *box = ui__box();
  if (!(++ui__s.commits & LATCH_EVERY)) ui__latch();
  if (box->columns <= 1) {
    box->y = cell->y + h + ui_metrics.gap;
    return;
  }
  box->row_x = cell->x + cell->w + ui_metrics.gap;
  if (h > box->row_h) box->row_h = h;
  if (++box->column == box->columns) ui__flush_row(box);
}

ui_rect_t ui__place(int natural_w, int natural_h)
{
  ui_rect_t rect = ui__cell(natural_w);
  if (ui__s.next_h) {
    natural_h = ui__s.next_h;
    ui__s.next_h = 0;
  }
  rect.h = natural_h;
  ui__commit(&rect, natural_h);
  return rect;
}

int ui__remaining(void)
{
  ui__box_t *box = ui__box();
  int y = box->column ? box->row_y : box->y, left = box->bottom - y;
  return left > ui_metrics.row ? left : ui_metrics.row;
}

static int content_end(ui__box_t *box)
{
  ui__flush_row(box);
  return box->y > box->top ? box->y - ui_metrics.gap : box->top;
}

void ui_columns(uint8_t count, const int *widths) { ui__set_columns(ui__box(), count, widths); }

void ui_height(int h) { ui__s.next_h = h; }

void ui_space(int h) { ui__place(0, h); }

void ui_separator(void)
{
  const ui_style_t *style = ui__style(&ui_style_separator);
  int pad = ui__pad_y(style);
  ui_rect_t rect = ui__place(0, 2 * pad + 1);
  ui__frame(&(ui_rect_t){rect.x, rect.y + pad, rect.w, 1}, style, UI_NORMAL);
}

void ui_panel_begin(const char *title)
{
  const ui_style_t *style = ui__style(&ui_style_panel);
  ui__box_t *parent = ui__box();
  ui_rect_t cell = ui__cell(parent->width);
  int frame = ui__frame_at(&cell, style, UI_NORMAL);
  uint8_t index = parent->children++;
  unsigned id = ui__hash(ui__hash(parent->id, &index, sizeof index), title ? title : "", title ? strlen(title) : 0);
  ui__box_t *box = ui__push(UI__PANEL, &cell, id);
  ui_rect_t inner = ui__inset(&cell, style);
  box->frame = frame;
  box->style = style;
  box->left = inner.x;
  box->width = inner.w;
  box->y = box->top = inner.y;
  box->bottom = parent->bottom - ui__pad_y(style);
  box->state = UI_NORMAL;
  uint8_t fg = ui__resolve(style, UI_NORMAL, 1);
  if (fg) box->fg = fg;
  if (title) {
    uint8_t font = ui__font_of(style);
    ui_rect_t line = ui__place(0, ui__text_h(font));
    ui__draw_label(&line, title, font, box->fg, style->text & UI_ALIGN_MASK);
  }
}

void ui_panel_end(void)
{
  ui__box_t *box = ui__box();
  if (box->kind != UI__PANEL) return;
  int h = content_end(box) + ui__pad_y(box->style) - box->rect.y;
  ui_rect_t cell = box->rect;
  ui__patch_height(box->frame, h);
  ui__pop();
  ui__commit(&cell, h);
}

void ui_scroll_begin(ui_scroll_t *scroll, int h)
{
  ui__box_t *parent = ui__box();
  ui_rect_t cell = ui__cell(parent->width);
  cell.h = h == UI_FILL ? ui__remaining() : h;
  ui__box_t *box = ui__push(UI__SCROLL, &cell, ui__hash(parent->id, &scroll, sizeof scroll));
  box->owner = scroll;
  box->width = cell.w - ui_metrics.scrollbar - ui_metrics.gap;
  box->y = box->top = cell.y - scroll->y;
  box->bottom = box->top + cell.h;
  box->clip = ui__intersect(&parent->clip, &cell);
  ui__clip(&box->clip);
  if (ui__s.scroll_count < UI_SCROLLS) {
    box->scroll = (int8_t)ui__s.scroll_count;
    ui__scroll_rec_t *record = &ui__s.scrolls[ui__s.scroll_count++];
    record->scroll = scroll;
    record->view = cell;
    record->max = 0;
  }
}

void ui__scrollbar(const ui_rect_t *area, int offset, int content, bool focused)
{
  if (content <= area->h || area->h <= 0) return;
  const ui_style_t *style = &ui_style_scrollbar;
  int w = ui_metrics.scrollbar, thumb = area->h * area->h / content, travel;
  if (thumb < THUMB_MIN) thumb = THUMB_MIN;
  travel = area->h - thumb;
  ui_rect_t track = {area->x + area->w - w, area->y, w, area->h};
  ui__frame(&track, style, UI_NORMAL);
  ui__frame(&(ui_rect_t){track.x, track.y + (int)((long)travel * offset / (content - area->h)), w, thumb}, style,
            focused ? UI_FOCUS : UI_ON);
}

void ui_scroll_end(void)
{
  ui__box_t *box = ui__box();
  if (box->kind != UI__SCROLL) return;
  ui_scroll_t *scroll = box->owner;
  ui_rect_t cell = box->rect;
  int content = content_end(box) - box->top, max = content > cell.h ? content - cell.h : 0;
  bool focused = false;
  scroll->content = content;
  if (box->scroll >= 0) ui__s.scrolls[box->scroll].max = max;
  if (!box->focusables) {
    focused = ui__focusable(box->id, &cell);
    ui__takes(UI__TAKE_SIDES);
    box->focusables = false;
    if (focused && ui__active(box->id)) {
      if (ui__take(sk_Left)) scroll->y -= cell.h;
      if (ui__take(sk_Right)) scroll->y += cell.h;
    }
  }
  int y = scroll->y < 0 ? 0 : scroll->y > max ? max : scroll->y;
  if (y != scroll->y) {
    scroll->y = y;
    ui__request_frame();
  }
  ui__scrollbar(&cell, scroll->y, content, focused);
  ui__pop();
  ui__commit(&cell, cell.h);
}
