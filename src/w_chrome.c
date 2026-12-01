#include <string.h>
#include "internal.h"

static const uint8_t softkey_codes[UI_SOFTKEYS] = {sk_Yequ, sk_Window, sk_Zoom, sk_Trace, sk_Graph};

void ui_titlebar(const char *title, const char *right)
{
  const ui_style_t *style = ui__style(&ui_style_titlebar);
  ui__box_t *root = &ui__s.boxes[0];
  ui_rect_t rect = {0, 0, UI_SCREEN_W, ui_metrics.titlebar};
  uint8_t font = ui__font_of(style), fg = ui__resolve(style, UI_NORMAL, 1);
  if (!fg) fg = root->fg;
  ui__frame(&rect, style, UI_NORMAL);
  ui_rect_t inner = ui__inset(&rect, style);
  if (right) {
    int w = ui__width(right, strlen(right), font);
    ui__draw_label(&(ui_rect_t){inner.x + inner.w - w, inner.y, w, inner.h}, right, font, fg, UI_ALIGN_LEFT);
    inner.w -= w + ui_metrics.gap;
  }
  if (title) ui__draw_label(&inner, title, font, fg, style->text & UI_ALIGN_MASK);
  int top = rect.h + ui_metrics.margin;
  if (root->top < top) {
    root->y += top - root->top;
    root->top = top;
  }
}

int ui_softkeys(const char *const *labels)
{
  const ui_style_t *style = ui__style(&ui_style_softkey);
  ui__box_t *root = &ui__s.boxes[0];
  int h = ui_metrics.softkeys, w = UI_SCREEN_W / UI_SOFTKEYS, y = UI_SCREEN_H - h, pressed = -1;
  uint8_t font = ui__font_of(style);
  bool listening = ui__s.top_layer == 0 && ui__s.layers == 0;
  for (uint8_t i = 0; i < UI_SOFTKEYS; i++) {
    bool hit = labels[i] && listening && ui__take(softkey_codes[i]);
    if (hit) pressed = i;
    uint8_t state = hit ? UI_ACTIVE : UI_NORMAL;
    ui_rect_t rect = {i * w, y, w, h};
    ui__frame_ring(&rect, style, state, false);
    if (!labels[i]) continue;
    uint8_t fg = ui__resolve(style, state, 1);
    ui_rect_t inner = ui__inset(&rect, style);
    ui__draw_label(&inner, labels[i], font, fg ? fg : root->fg, UI_ALIGN_CENTER);
  }
  if (root->bottom > y - ui_metrics.margin) root->bottom = y - ui_metrics.margin;
  return pressed;
}
