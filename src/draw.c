#include <string.h>
#include "internal.h"

#define TRANSPARENT 0
#define BORDER_SHIFT 4
#define NIBBLE 15
#define RING_GAP 2
#define MAX_RADIUS 3
#define BITS 8
#define TOP_BIT 0x80

typedef struct {
  ui_draw_fn draw;
  void *context;
  unsigned version;
} canvas_t;

static const uint8_t corner[MAX_RADIUS + 1][MAX_RADIUS] = {{0}, {1}, {2, 1}, {3, 1, 1}};

static const uint8_t *payload(const ui__cmd_t *head) { return (const uint8_t *)(head + 1); }

uint8_t ui__index(uint8_t slot, bool dim)
{
  if (dim) slot = slot < UI_ROLES ? (ui_dimmed[slot] ? ui_dimmed[slot] : slot) : UI_DIM_TEXT;
  return (uint8_t)(UI_PALETTE_BASE + slot);
}

static bool usable(uint8_t slot) { return slot && slot != UI_NONE; }

static void bar(int x, int y, int w, int h)
{
  if (w > 0 && h > 0) gfx_FillRectangle(x, y, w, h);
}

static void fill(int x, int y, int w, int h, uint8_t index)
{
  gfx_SetColor(index);
  bar(x, y, w, h);
}

static void rounded(int x, int y, int w, int h, uint8_t radius, uint8_t index)
{
  gfx_SetColor(index);
  bar(x, y + radius, w, h - 2 * radius);
  for (uint8_t i = 0; i < radius; i++) {
    int inset = corner[radius][i];
    bar(x + inset, y + i, w - 2 * inset, 1);
    bar(x + inset, y + h - 1 - i, w - 2 * inset, 1);
  }
}

static void edges(int x, int y, int w, int h, uint8_t width, uint8_t sides, uint8_t radius, bool lower)
{
  for (uint8_t k = 0; k < width; k++) {
    int cut = k ? 0 : radius, rx = x + k, ry = y + k, rw = w - 2 * k, rh = h - 2 * k;
    if (sides & (lower ? UI_BOTTOM : UI_TOP)) bar(rx + cut, lower ? ry + rh - 1 : ry, rw - 2 * cut, 1);
    if (sides & (lower ? UI_RIGHT : UI_LEFT)) bar(lower ? rx + rw - 1 : rx, ry + cut, 1, rh - 2 * cut);
  }
  for (uint8_t i = 1; i < radius; i++) {
    int inset = corner[radius][i], run = corner[radius][i - 1] - inset, row = lower ? y + h - 1 - i : y + i;
    if (run < 1) run = 1;
    bar(x + inset, row, run, 1);
    bar(x + w - inset - run, row, run, 1);
  }
}

static void border(int x, int y, int w, int h, const ui__look_t *frame, bool dim)
{
  uint8_t width = frame->border >> BORDER_SHIFT, sides = frame->border & NIBBLE;
  if (!sides) sides = UI_ALL;
  uint8_t radius = sides == UI_ALL && usable(frame->hi) && usable(frame->lo) ? frame->radius : 0;
  if (usable(frame->hi)) {
    gfx_SetColor(ui__index(frame->hi, dim));
    edges(x, y, w, h, width, sides, radius, false);
  }
  if (usable(frame->lo)) {
    gfx_SetColor(ui__index(frame->lo, dim));
    edges(x, y, w, h, width, sides, radius, true);
  }
}

void ui__draw_frame(const ui__cmd_t *head, const ui_rect_t *clip, bool dim)
{
  const ui__look_t *frame = (const ui__look_t *)payload(head);
  int x = head->x, y = head->y, w = head->w, h = head->h;
  (void)clip;
  if (frame->ring) {
    gfx_SetColor(ui__index(frame->ring, dim));
    gfx_Rectangle(x, y, w, h);
    x += RING_GAP;
    y += RING_GAP;
    w -= 2 * RING_GAP;
    h -= 2 * RING_GAP;
  }
  if (frame->shadow && frame->shade) {
    int dx = frame->shadow >> BORDER_SHIFT, dy = frame->shadow & NIBBLE;
    w -= dx;
    h -= dy;
    rounded(x + dx, y + dy, w, h, frame->radius, ui__index(frame->shade, dim));
  }
  if (usable(frame->bg)) rounded(x, y, w, h, frame->radius, ui__index(frame->bg, dim));
  if (frame->border >> BORDER_SHIFT) border(x, y, w, h, frame, dim);
}

static bool inside(const ui__cmd_t *head, const ui_rect_t *clip)
{
  return head->x >= clip->x && head->y >= clip->y && head->x + head->w <= clip->x + clip->w &&
         head->y + head->h <= clip->y + clip->h;
}

static void scaled_text(const ui__cmd_t *head, const char *text, uint8_t scale, uint8_t index)
{
  int x = head->x;
  for (; *text; text++) {
    const gfx_sprite_t *glyph = gfx_GetSpriteChar(*text);
    for (int row = 0; row < glyph->height; row++)
      for (int col = 0; col < glyph->width; col++)
        if (glyph->data[row * glyph->width + col] != TRANSPARENT)
          fill(x + col * scale, head->y + row * scale, scale, scale, index);
    x += (int)gfx_GetCharWidth(*text);
  }
}

static void clipping(bool on)
{
  static bool clipped;
  if (clipped == on) return;
  gfx_SetTextConfig(on ? gfx_text_clip : gfx_text_noclip);
  clipped = on;
}

void ui__draw_text(const ui__cmd_t *head, const ui_rect_t *clip, bool dim)
{
  const uint8_t *data = payload(head);
  const char *text = (const char *)data + 2;
  uint8_t index = ui__index(data[0], dim), scale = ui_fonts[data[1]].scale;
  bool whole = inside(head, clip);
  ui__font(data[1]);
  gfx_SetTextFGColor(index);
  if (!whole && scale > 1) {
    scaled_text(head, text, scale, index);
    return;
  }
  clipping(!whole);
  gfx_PrintStringXY(text, head->x, head->y);
}

void ui__draw_glyph(const ui__cmd_t *head, const ui_rect_t *clip, bool dim)
{
  const uint8_t *data = payload(head);
  const uint8_t *glyph;
  uint8_t scale = data[1];
  memcpy(&glyph, data + 2, sizeof glyph);
  (void)clip;
  gfx_SetColor(ui__index(data[0], dim));
  for (uint8_t row = 0; row < UI_GLYPH_SIZE; row++)
    for (uint8_t col = 0; col < BITS; col++)
      if (glyph[row] & (TOP_BIT >> col)) gfx_FillRectangle(head->x + col * scale, head->y + row * scale, scale, scale);
}

void ui__draw_sprite(const ui__cmd_t *head, const ui_rect_t *clip, bool dim)
{
  const uint8_t *data = payload(head);
  const gfx_sprite_t *sprite;
  uint8_t scale = data[0];
  memcpy(&sprite, data + 1, sizeof sprite);
  (void)dim;
  if (scale == 1) {
    gfx_Sprite(sprite, head->x, head->y);
    return;
  }
  if (inside(head, clip)) {
    gfx_ScaledSprite_NoClip(sprite, (uint24_t)head->x, (uint8_t)head->y, scale, scale);
    return;
  }
  for (int row = 0; row < sprite->height; row++)
    for (int col = 0; col < sprite->width; col++)
      fill(head->x + col * scale, head->y + row * scale, scale, scale, sprite->data[row * sprite->width + col]);
}

void ui__draw_canvas(const ui__cmd_t *head, const ui_rect_t *clip, bool dim)
{
  canvas_t canvas;
  memcpy(&canvas, payload(head), sizeof canvas);
  (void)clip;
  (void)dim;
  canvas.draw((ui_rect_t){head->x, head->y, head->w, head->h}, canvas.context);
  ui__s.font = UI_NONE;
  ui__text_setup();
}

void ui__text_setup(void)
{
  gfx_SetTextConfig(gfx_text_noclip);
  clipping(true);
  gfx_SetTextTransparentColor(TRANSPARENT);
  gfx_SetTextBGColor(TRANSPARENT);
}
