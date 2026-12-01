#include <string.h>
#include "internal.h"

#define BORDER_SHIFT 4
#define NIBBLE 15
#define RING_GAP 2
#define MAX_RADIUS 3

typedef struct {
  ui_draw_fn draw;
  void *context;
  unsigned version;
} canvas_t;

static uint8_t *current(int **used, int *capacity)
{
  *used = ui__s.overlay ? &ui__s.over_now_used : &ui__s.base_now_used;
  *capacity = ui__s.overlay ? UI_OVERLAY_COMMANDS : UI_COMMANDS;
  return ui__s.overlay ? ui__s.over_now : ui__s.base_now;
}

static uint8_t *record(ui__drawer_t draw, const ui_rect_t *box, size_t payload, bool cull)
{
  const ui_rect_t *clip = &ui__s.clip;
  if (cull && (box->x >= clip->x + clip->w || box->y >= clip->y + clip->h || box->x + box->w <= clip->x ||
               box->y + box->h <= clip->y || box->w <= 0 || box->h <= 0))
    return NULL;
  int *used, capacity;
  uint8_t *buffer = current(&used, &capacity);
  size_t size = sizeof(ui__cmd_t) + payload;
  if (*used + (int)size > capacity) {
    ui__s.overflow = true;
    return NULL;
  }
  ui__cmd_t *head = (ui__cmd_t *)(buffer + *used);
  head->draw = draw;
  head->size = (uint8_t)size;
  head->whole = 0;
  head->x = box->x;
  head->y = box->y;
  head->w = box->w;
  head->h = box->h;
  *used += (int)size;
  return (uint8_t *)(head + 1);
}

uint8_t ui__resolve(const ui_style_t *style, uint8_t state, uint8_t field)
{
  const uint8_t *colors = &style->c[state].bg;
  if (colors[field]) return colors[field];
  if (state == UI_ACTIVE && (&style->c[UI_FOCUS].bg)[field]) return (&style->c[UI_FOCUS].bg)[field];
  return (&style->c[UI_NORMAL].bg)[field];
}

static int add_frame(const ui_rect_t *area, const ui_style_t *style, uint8_t state, bool ring, bool cull)
{
  ui_rect_t rect = *area;
  ui__look_t frame = {
      .bg = ui__resolve(style, state, 0),
      .hi = ui__resolve(style, state, 2),
      .lo = ui__resolve(style, state, 3),
      .border = style->border,
      .radius = style->radius < MAX_RADIUS ? style->radius : MAX_RADIUS,
      .shadow = style->shade ? style->shadow : 0,
      .shade = style->shade,
      .ring = ring && (style->text & UI_RING) ? ui__resolve(style, UI_FOCUS, 2) : 0,
  };
  bool paints = (frame.bg && frame.bg != UI_NONE) || frame.ring || frame.shadow ||
                ((frame.border >> BORDER_SHIFT) && (frame.hi || frame.lo));
  if (cull && !paints) return -1;
  if (frame.ring)
    rect = (ui_rect_t){rect.x - RING_GAP, rect.y - RING_GAP, rect.w + 2 * RING_GAP, rect.h + 2 * RING_GAP};
  rect.w += frame.shadow >> BORDER_SHIFT;
  rect.h += frame.shadow & NIBBLE;
  int *used, capacity;
  current(&used, &capacity);
  int offset = *used;
  uint8_t *data = record(ui__draw_frame, &rect, sizeof frame, cull);
  if (!data) return -1;
  memcpy(data, &frame, sizeof frame);
  return offset;
}

void ui__frame_ring(const ui_rect_t *rect, const ui_style_t *style, uint8_t state, bool ring)
{ add_frame(rect, style, state, ring, true); }

void ui__frame(const ui_rect_t *rect, const ui_style_t *style, uint8_t state)
{ add_frame(rect, style, state, state == UI_FOCUS || state == UI_ACTIVE, true); }

int ui__frame_at(const ui_rect_t *rect, const ui_style_t *style, uint8_t state)
{ return add_frame(rect, style, state, false, false); }

void ui__patch_height(int offset, int h)
{
  if (offset < 0) return;
  int *used, capacity;
  ui__cmd_t *head = (ui__cmd_t *)(current(&used, &capacity) + offset);
  const ui__look_t *frame = (const ui__look_t *)(head + 1);
  head->h = h + (frame->shadow & NIBBLE) + (frame->ring ? 2 * RING_GAP : 0);
}

void ui__fill(const ui_rect_t *rect, uint8_t slot)
{
  ui__look_t frame = {.bg = slot};
  uint8_t *data = record(ui__draw_frame, rect, sizeof frame, true);
  if (data) memcpy(data, &frame, sizeof frame);
}

void ui__glyph(int x, int y, const uint8_t *glyph, uint8_t slot, uint8_t scale)
{
  if (!glyph) return;
  int size = UI_GLYPH_SIZE * scale;
  uint8_t *data = record(ui__draw_glyph, &(ui_rect_t){x, y, size, size}, 2 + sizeof glyph, true);
  if (!data) return;
  data[0] = slot;
  data[1] = scale;
  memcpy(data + 2, &glyph, sizeof glyph);
}

void ui__text_sized(int x, int y, const char *text, size_t length, uint8_t slot, uint8_t font, int w)
{
  if (length > UI_TEXT_MAX) length = UI_TEXT_MAX;
  if (!length) return;
  uint8_t *data = record(ui__draw_text, &(ui_rect_t){x, y, w, ui__text_h(font)}, 2 + length + 1, true);
  if (!data) return;
  data[0] = slot;
  data[1] = font;
  memcpy(data + 2, text, length);
  data[2 + length] = '\0';
}

void ui__text_at(int x, int y, const char *text, size_t length, uint8_t slot, uint8_t font)
{
  if (length > UI_TEXT_MAX) length = UI_TEXT_MAX;
  ui__text_sized(x, y, text, length, slot, font, ui__width(text, length, font));
}

void ui__sprite(int x, int y, const gfx_sprite_t *sprite, uint8_t scale)
{
  ui_rect_t box = {x, y, sprite->width * scale, sprite->height * scale};
  uint8_t *data = record(ui__draw_sprite, &box, 1 + sizeof sprite, true);
  if (!data) return;
  data[0] = scale;
  memcpy(data + 1, &sprite, sizeof sprite);
}

void ui__canvas_cmd(const ui_rect_t *rect, ui_draw_fn draw, void *context, unsigned version)
{
  canvas_t canvas = {draw, context, version};
  uint8_t *data = record(ui__draw_canvas, rect, sizeof canvas, true);
  if (!data) return;
  memcpy(data, &canvas, sizeof canvas);
  ((ui__cmd_t *)data - 1)->whole = 1;
  ui__s.spread_hook = ui__spread;
}

void ui__clip(const ui_rect_t *rect)
{
  ui__s.clip = *rect;
  record(NULL, rect, 0, false);
}
