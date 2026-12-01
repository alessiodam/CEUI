#include <string.h>
#include "tests.h"

#define ROOT_ID 0x5A17u

static uint8_t text_scale = 1;

unsigned int gfx_GetCharWidth(const char c)
{
  (void)c;
  return FAKE_CHAR_WIDTH * text_scale;
}

unsigned int gfx_GetStringWidth(const char *string) { return (unsigned)strlen(string) * FAKE_CHAR_WIDTH * text_scale; }

uint8_t *gfx_SetFontData(const uint8_t *data)
{
  (void)data;
  return NULL;
}

void gfx_SetFontSpacing(const uint8_t *spacing) { (void)spacing; }

void gfx_SetMonospaceFont(uint8_t spacing) { (void)spacing; }

void gfx_SetTextScale(uint8_t width_scale, uint8_t height_scale)
{
  (void)height_scale;
  text_scale = width_scale;
}

void gfx_End(void) {}

unsigned long ui_ms(void) { return 0; }

void ui__render_init(void) {}

void ui__render(void) {}

void ui__input_init(void) {}

void ui__input_exit(void) {}

uint8_t ui__poll(void) { return 0; }

void ui__latch(void) {}

void ui__clip(const ui_rect_t *rect) { ui__s.clip = *rect; }

uint8_t ui__resolve(const ui_style_t *style, uint8_t state, uint8_t field)
{
  (void)style;
  (void)state;
  (void)field;
  return 0;
}

void ui__frame(const ui_rect_t *rect, const ui_style_t *style, uint8_t state)
{
  (void)rect;
  (void)style;
  (void)state;
}

int ui__frame_at(const ui_rect_t *rect, const ui_style_t *style, uint8_t state)
{
  (void)rect;
  (void)style;
  (void)state;
  return -1;
}

void ui__patch_height(int offset, int h)
{
  (void)offset;
  (void)h;
}

void ui__text_at(int x, int y, const char *text, size_t length, uint8_t slot, uint8_t font)
{
  (void)x;
  (void)y;
  (void)text;
  (void)length;
  (void)slot;
  (void)font;
}

void ui__text_sized(int x, int y, const char *text, size_t length, uint8_t slot, uint8_t font, int w)
{
  (void)x;
  (void)y;
  (void)text;
  (void)length;
  (void)slot;
  (void)font;
  (void)w;
}

ui__box_t *fake_frame(void)
{
  memset(&ui__s, 0, sizeof ui__s);
  gfx_SetTextScale(1, 1);
  ui__s.enabled = true;
  ui__s.clip = (ui_rect_t){0, 0, UI_SCREEN_W, UI_SCREEN_H};
  ui__box_t *root = ui__push(UI__ROOT, &ui__s.clip, ROOT_ID);
  root->left = ui_metrics.margin;
  root->width = UI_SCREEN_W - 2 * ui_metrics.margin;
  root->y = root->top = ui_metrics.margin;
  root->bottom = UI_SCREEN_H - ui_metrics.margin;
  return root;
}
