#include <string.h>
#include "internal.h"

#define BORDER_SHIFT 4
#define ICON_SCALE 2

static bool paints(const ui_style_t *style, uint8_t state)
{
  uint8_t bg = ui__resolve(style, state, 0);
  return (bg && bg != UI_NONE) || (style->border >> BORDER_SHIFT) || style->shadow;
}

uint8_t ui__fg(const ui_style_t *style, uint8_t state)
{
  uint8_t fg = ui__resolve(style, state, 1);
  return fg ? fg : ui__box()->fg;
}

void ui__text_widget(const char *text, const ui_style_t *part, bool wrap)
{
  const ui_style_t *style = ui__style(part);
  ui__box_t *box = ui__box();
  uint8_t state = ui__s.enabled ? box->state : UI_DISABLED;
  uint8_t font = ui__font_of(style), align = style->text & UI_ALIGN_MASK, fg = ui__fg(style, state);
  int pad_x = ui__pad_x(style), pad_y = ui__pad_y(style), line_h = ui__text_h(font);
  ui_rect_t cell = ui__cell(ui__auto_column() ? ui__width(text, strlen(text), font) + 2 * pad_x : 0);
  int frame = paints(style, state) ? ui__frame_at(&cell, style, state) : -1;
  ui_rect_t inner = {cell.x + pad_x, cell.y + pad_y, cell.w - 2 * pad_x, line_h};
  int h = wrap ? ui__wrap(&inner, text, font, fg, align) * line_h : line_h;
  if (!wrap) ui__draw_label(&inner, text, font, fg, align);
  h += 2 * pad_y;
  if (ui__s.next_h) {
    h = ui__s.next_h;
    ui__s.next_h = 0;
  }
  ui__patch_height(frame, h);
  ui__commit(&cell, h);
}

void ui_heading(const char *text) { ui__text_widget(text, &ui_style_heading, true); }

void ui_text(const char *text) { ui__text_widget(text, &ui_style_text, true); }

void ui_caption(const char *text) { ui__text_widget(text, &ui_style_caption, true); }

void ui_label(const char *text) { ui__text_widget(text, &ui_style_text, false); }

int ui__labeled(const char *label, ui_rect_t *row, uint8_t state)
{
  if (!label) return row->x;
  int w = ui_metrics.label < row->w / 2 ? ui_metrics.label : row->w / 2;
  const ui_style_t *style = &ui_style_text;
  uint8_t font = ui__font_of(style);
  ui__draw_label(&(ui_rect_t){row->x, row->y, w - ui_metrics.gap, row->h}, label, font,
                 ui__fg(style, state == UI_DISABLED ? UI_DISABLED : ui__box()->state), UI_ALIGN_LEFT);
  row->x += w;
  row->w -= w;
  return row->x;
}

bool ui__pressed(unsigned id) { return ui__active(id) && (ui__take(sk_Enter) || ui__take(sk_2nd)); }

bool ui_button(const char *label)
{
  const ui_style_t *style = ui__style(&ui_style_button);
  unsigned id = ui__id(label, strlen(label));
  uint8_t font = ui__font_of(style);
  int pad_x = ui__pad_x(style), pad_y = ui__pad_y(style);
  int natural_w = ui__auto_column() ? ui__width(label, strlen(label), font) + 2 * pad_x : 0;
  ui_rect_t rect = ui__place(natural_w, ui__text_h(font) + 2 * pad_y);
  bool focused = ui__focusable(id, &rect), hit = focused && ui__pressed(id);
  uint8_t state = ui__state(focused, hit, false);
  ui__frame(&rect, style, state);
  ui_rect_t inner = ui__inset(&rect, style);
  ui__draw_label(&inner, label, font, ui__fg(style, state), style->text & UI_ALIGN_MASK);
  ui__s.last_focused = focused;
  return hit;
}

bool ui_icon_button(const uint8_t *glyph, const char *label)
{
  const ui_style_t *style = ui__style(&ui_style_button);
  unsigned id = ui__id(label, strlen(label));
  uint8_t font = ui__font_of(style);
  int pad_x = ui__pad_x(style), pad_y = ui__pad_y(style), icon = UI_GLYPH_SIZE * ICON_SCALE;
  int text_w = ui__width(label, strlen(label), font), text_h = ui__text_h(font);
  int natural_w = (text_w > icon ? text_w : icon) + 2 * pad_x;
  ui_rect_t rect = ui__place(natural_w, icon + ui_metrics.gap + text_h + 2 * pad_y);
  bool focused = ui__focusable(id, &rect), hit = focused && ui__pressed(id);
  uint8_t state = ui__state(focused, hit, false), fg = ui__fg(style, state);
  ui__frame(&rect, style, state);
  ui_rect_t inner = ui__inset(&rect, style);
  int top = inner.y + (inner.h - icon - ui_metrics.gap - text_h) / 2;
  ui__glyph(inner.x + (inner.w - icon) / 2, top, glyph, fg, ICON_SCALE);
  ui__draw_label(&(ui_rect_t){inner.x, top + icon + ui_metrics.gap, inner.w, text_h}, label, font, fg, UI_ALIGN_CENTER);
  ui__s.last_focused = focused;
  return hit;
}

void ui_image(const gfx_sprite_t *sprite, uint8_t scale)
{
  if (!scale) scale = 1;
  ui_rect_t rect = ui__place(sprite->width * scale, sprite->height * scale);
  ui__sprite(rect.x, rect.y, sprite, scale);
}

void ui_canvas(int h, ui_draw_fn draw, void *context, unsigned version)
{
  ui_rect_t rect = ui__place(ui__box()->width, h);
  ui__canvas_cmd(&rect, draw, context, version);
}
