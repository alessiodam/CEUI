#ifndef GRAPHX_H
#define GRAPHX_H

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define FAKE_CHAR_WIDTH 6

typedef struct gfx_sprite_t {
  uint8_t width;
  uint8_t height;
  uint8_t data[];
} gfx_sprite_t;

#define gfx_RGBTo1555(r, g, b) ((uint16_t)(((((r) & 255) >> 3) << 10) | ((((g) & 255) >> 3) << 5) | (((b) & 255) >> 3)))

void gfx_End(void);
unsigned int gfx_GetCharWidth(const char c);
unsigned int gfx_GetStringWidth(const char *string);
uint8_t *gfx_SetFontData(const uint8_t *data);
void gfx_SetFontSpacing(const uint8_t *spacing);
void gfx_SetMonospaceFont(uint8_t spacing);
void gfx_SetTextScale(uint8_t width_scale, uint8_t height_scale);

#endif
