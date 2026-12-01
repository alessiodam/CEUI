#include <string.h>
#include "internal.h"

#define EDGE 4
#define ANCHOR_GAP 2
#define OK_LABEL "OK"
#define CANCEL_LABEL "Cancel"

static const ui_rect_t screen = {0, 0, UI_SCREEN_W, UI_SCREEN_H};

static ui__box_t *open_layer(ui_rect_t rect, unsigned id, const ui_style_t *style)
{
  uint8_t layer = ui__s.layers < UI_LAYERS ? ++ui__s.layers : ui__s.layers;
  ui__s.dim = true;
  ui__box_t *box = ui__push(UI__OVERLAY, &rect, id);
  box->layer = layer;
  box->scroll = -1;
  box->state = UI_NORMAL;
  box->clip = screen;
  box->style = style;
  ui__s.overlay = true;
  ui__s.split = ui__s.over_now_used;
  ui__clip(&screen);
  box->frame = ui__frame_at(&rect, style, UI_NORMAL);
  ui_rect_t inner = ui__inset(&rect, style);
  box->left = inner.x;
  box->width = inner.w;
  box->y = box->top = inner.y;
  box->bottom = UI_SCREEN_H - EDGE;
  box->columns = 1;
  uint8_t fg = ui__resolve(style, UI_NORMAL, 1);
  if (fg) box->fg = fg;
  return box;
}

static int close_layer(void)
{
  ui__box_t *box = ui__box();
  ui__flush_row(box);
  int end = box->y > box->top ? box->y - ui_metrics.gap : box->top;
  int h = end + ui__pad_y(box->style) - box->rect.y;
  ui__patch_height(box->frame, h);
  uint8_t layer = box->layer;
  if (h != ui__s.layer_h[layer]) {
    ui__s.layer_h[layer] = h;
    ui__request_frame();
  }
  bool cleared = layer == ui__s.top_layer && ui__take(sk_Clear);
  ui__pop();
  return cleared;
}

bool ui_modal_begin(bool *open, const char *title)
{
  if (!*open) return false;
  const ui_style_t *style = ui__style(&ui_style_modal);
  uint8_t layer = ui__s.layers < UI_LAYERS ? ui__s.layers + 1 : ui__s.layers;
  int w = ui_metrics.modal, h = ui__s.layer_h[layer];
  int y = (UI_SCREEN_H - h) / 2;
  if (y < EDGE) y = EDGE;
  ui__box_t *box = open_layer((ui_rect_t){(UI_SCREEN_W - w) / 2, y, w, h}, ui__hash(0, &open, sizeof open), style);
  box->owner = open;
  if (title) ui__text_widget(title, &ui_style_heading, true);
  return true;
}

void ui_modal_end(void)
{
  ui__box_t *box = ui__box();
  if (box->kind != UI__OVERLAY) return;
  bool *open = box->owner;
  if (close_layer() && open) {
    *open = false;
    ui__request_frame();
  }
}

void ui_message(bool *open, const char *title, const char *text)
{
  if (!ui_modal_begin(open, title)) return;
  if (text) ui_text(text);
  if (ui_button(OK_LABEL)) *open = false;
  ui_modal_end();
}

int ui_confirm(bool *open, const char *title, const char *text, const char *yes)
{
  if (!ui_modal_begin(open, title)) return UI_PENDING;
  int answer = UI_PENDING;
  if (text) ui_text(text);
  ui_columns(2, NULL);
  if (ui_button(CANCEL_LABEL)) answer = UI_NO;
  if (ui_button(yes)) answer = UI_YES;
  ui_modal_end();
  if (answer != UI_PENDING) *open = false;
  else if (!*open) answer = UI_NO;
  return answer;
}

int ui_menu(bool *open, const char *const *items, uint8_t count)
{
  if (!*open) return -1;
  const ui_style_t *style = ui__style(&ui_style_menu), *item = &ui_style_menu_item;
  uint8_t layer = ui__s.layers < UI_LAYERS ? ui__s.layers + 1 : ui__s.layers, font = ui__font_of(item);
  if (layer > ui__s.top_layer) ui__s.anchor[layer] = ui__s.focus_rect;
  ui_rect_t anchor = ui__s.anchor[layer];
  int widest = 0, item_h = ui__text_h(font) + 2 * ui__pad_y(item);
  for (uint8_t i = 0; i < count; i++) {
    int w = ui__width(items[i], strlen(items[i]), font);
    if (w > widest) widest = w;
  }
  int w = widest + 2 * ui__pad_x(item) + 2 * ui__pad_x(style);
  int h = count * (item_h + ui_metrics.gap) - ui_metrics.gap + 2 * ui__pad_y(style);
  int x = anchor.x, y = anchor.y + anchor.h + ANCHOR_GAP;
  if (y + h > UI_SCREEN_H - EDGE) y = anchor.y - h - ANCHOR_GAP;
  if (y < EDGE) y = (UI_SCREEN_H - h) / 2;
  if (x + w > UI_SCREEN_W - EDGE) x = UI_SCREEN_W - EDGE - w;
  if (x < EDGE) x = EDGE;
  open_layer((ui_rect_t){x, y, w, h}, ui__hash(0, &items, sizeof items), style);
  int picked = -1;
  for (uint8_t i = 0; i < count; i++) {
    ui_next_id(i);
    ui_next_style(item);
    if (ui_button(items[i])) picked = i;
  }
  if (close_layer() || picked >= 0) {
    *open = false;
    ui__request_frame();
  }
  return picked;
}

static void draw_toast(void)
{
  if (!ui__s.toast[0]) return;
  const ui_style_t *style = &ui_style_toast;
  uint8_t font = ui__font_of(style);
  size_t length = strlen(ui__s.toast);
  int pad_x = ui__pad_x(style), pad_y = ui__pad_y(style);
  int w = ui__width(ui__s.toast, length, font) + 2 * pad_x, h = ui__text_h(font) + 2 * pad_y;
  ui__box_t *root = &ui__s.boxes[0];
  if (w > root->width) w = root->width;
  ui_rect_t rect = {(UI_SCREEN_W - w) / 2, root->bottom - h - ui_metrics.gap, w, h};
  ui__s.depth = 1;
  ui__s.top = root;
  ui__s.overlay = true;
  ui__clip(&screen);
  ui__frame(&rect, style, UI_NORMAL);
  ui_rect_t inner = ui__inset(&rect, style);
  ui__draw_label(&inner, ui__s.toast, font, ui__resolve(style, UI_NORMAL, 1), UI_ALIGN_CENTER);
}

void ui_toast(const char *text)
{
  strncpy(ui__s.toast, text, UI_TOAST_SIZE - 1);
  ui__s.toast[UI_TOAST_SIZE - 1] = '\0';
  ui__s.toast_until = ui_ms() + UI_TOAST_MS;
  ui__s.toast_hook = draw_toast;
}
