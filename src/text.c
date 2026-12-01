#include <string.h>
#include "internal.h"

#define ELLIPSIS "..."
#define ELLIPSIS_LENGTH 3
#define PRINTABLE_FIRST 0x20
#define PRINTABLE_LAST 0x7E
#define DECIMAL 10
#define HEX 16
#define DIGITS_MAX 20
char ui__clean(char c) { return c >= PRINTABLE_FIRST && c <= PRINTABLE_LAST ? c : '?'; }

void ui__font(uint8_t font)
{
  if (font >= UI_FONTS) font = 0;
  if (ui__s.font == font) return;
  const ui_font_t *entry = &ui_fonts[font];
  uint8_t scale = entry->scale ? entry->scale : 1;
  gfx_SetFontData(entry->data);
  gfx_SetFontSpacing(entry->spacing);
  gfx_SetMonospaceFont(entry->monospace);
  gfx_SetTextScale(scale, scale);
  ui__s.font = font;
}

uint8_t ui__font_of(const ui_style_t *style) { return (uint8_t)((style->text & UI_FONT_MASK) >> 2); }

int ui__text_h(uint8_t font)
{
  uint8_t scale = font < UI_FONTS && ui_fonts[font].scale ? ui_fonts[font].scale : 1;
  return UI_FONT_HEIGHT * scale;
}

int ui__width(const char *text, size_t length, uint8_t font)
{
  int w = 0;
  size_t i = 0;
  ui__font(font);
  while (i < length && text[i] >= PRINTABLE_FIRST && text[i] <= PRINTABLE_LAST) i++;
  if (!text[i]) return (int)gfx_GetStringWidth(text);
  for (i = 0; i < length && text[i]; i++) w += (int)gfx_GetCharWidth(ui__clean(text[i]));
  return w;
}

size_t ui__break(const char *text, int width, uint8_t font, int *used)
{
  size_t n = 0, space = 0;
  int w = 0, at_space = 0;
  ui__font(font);
  if (!strchr(text, '\n')) {
    size_t length = strlen(text);
    int whole = ui__width(text, length, font);
    if (whole <= width) {
      *used = whole;
      return length;
    }
  }
  while (text[n] && text[n] != '\n') {
    int c = (int)gfx_GetCharWidth(ui__clean(text[n]));
    if (w + c > width) {
      if (space) {
        *used = at_space;
        return space;
      }
      *used = n ? w : c;
      return n ? n : 1;
    }
    if (text[n] == ' ') {
      space = n;
      at_space = w;
    }
    w += c;
    n++;
  }
  *used = w;
  return n;
}

size_t ui__next_line(const char *text, size_t length)
{
  if (text[length] == '\n') return length + 1;
  while (text[length] == ' ') length++;
  return length;
}

int ui__lines(const char *text, int width, uint8_t font)
{
  int lines = 0, used;
  size_t at = 0;
  do {
    at += ui__next_line(text + at, ui__break(text + at, width, font, &used));
    lines++;
  } while (text[at]);
  return lines;
}

int ui__wrap(const ui_rect_t *area, const char *text, uint8_t font, uint8_t slot, uint8_t align)
{
  int line_h = ui__text_h(font), lines = 0, used;
  int clip_top = ui__s.clip.y, clip_bottom = ui__s.clip.y + ui__s.clip.h;
  size_t at = 0;
  do {
    size_t length = ui__break(text + at, area->w, font, &used);
    int y = area->y + lines * line_h;
    if (y + line_h > clip_top && y < clip_bottom && length) {
      int x = area->x;
      if (align == UI_ALIGN_CENTER) x += (area->w - used) / 2;
      else if (align == UI_ALIGN_RIGHT) x += area->w - used;
      ui__text_sized(x, y, text + at, length, slot, font, used);
    }
    lines++;
    at += ui__next_line(text + at, length);
  } while (text[at]);
  return lines;
}

void ui__draw_label(const ui_rect_t *rect, const char *text, uint8_t font, uint8_t slot, uint8_t align)
{
  size_t length = strlen(text);
  int w = ui__width(text, length, font), h = ui__text_h(font), y = rect->y + (rect->h - h) / 2;
  if (w > rect->w) {
    char line[UI_TEXT_MAX + ELLIPSIS_LENGTH + 1];
    int dots = ui__width(ELLIPSIS, ELLIPSIS_LENGTH, font);
    if (length > UI_TEXT_MAX) length = UI_TEXT_MAX;
    while (length && ui__width(text, length, font) + dots > rect->w) length--;
    memcpy(line, text, length);
    memcpy(line + length, ELLIPSIS, ELLIPSIS_LENGTH + 1);
    ui__text_at(rect->x, y, line, length + ELLIPSIS_LENGTH, slot, font);
    return;
  }
  int x = rect->x;
  if (align == UI_ALIGN_CENTER) x += (rect->w - w) / 2;
  else if (align == UI_ALIGN_RIGHT) x += rect->w - w;
  ui__text_sized(x, y, text, length, slot, font, w);
}

static size_t put(char *out, size_t size, size_t n, char c)
{
  if (n + 1 < size) out[n] = c;
  return n + 1;
}

static size_t put_number(char *out, size_t size, size_t n, unsigned long value, unsigned base)
{
  char digits[DIGITS_MAX];
  size_t count = 0;
  do {
    unsigned digit = (unsigned)(value % base);
    digits[count++] = (char)(digit < DECIMAL ? '0' + digit : 'a' + digit - DECIMAL);
    value /= base;
  } while (value);
  while (count) n = put(out, size, n, digits[--count]);
  return n;
}

size_t ui__format(char *out, size_t size, const char *format, va_list args)
{
  size_t n = 0;
  for (; *format; format++) {
    if (*format != '%') {
      n = put(out, size, n, *format);
      continue;
    }
    bool is_long = *++format == 'l';
    if (is_long) format++;
    switch (*format) {
    case 's':
      for (const char *s = va_arg(args, const char *); s && *s; s++) n = put(out, size, n, *s);
      break;
    case 'c': n = put(out, size, n, (char)va_arg(args, int)); break;
    case 'd': {
      long value = is_long ? va_arg(args, long) : va_arg(args, int);
      if (value < 0) n = put(out, size, n, '-');
      n = put_number(out, size, n, value < 0 ? 0UL - (unsigned long)value : (unsigned long)value, DECIMAL);
      break;
    }
    case 'u':
    case 'x': {
      unsigned long value = is_long ? va_arg(args, unsigned long) : va_arg(args, unsigned);
      n = put_number(out, size, n, value, *format == 'x' ? HEX : DECIMAL);
      break;
    }
    case '\0': format--; break;
    default: n = put(out, size, n, *format); break;
    }
  }
  if (size) out[n < size ? n : size - 1] = '\0';
  return n;
}

const char *ui_fmt(const char *format, ...)
{
  char *out = ui__s.fmt[ui__s.fmt_slot];
  ui__s.fmt_slot = (uint8_t)((ui__s.fmt_slot + 1) % UI_FMT_SLOTS);
  va_list args;
  va_start(args, format);
  ui__format(out, UI_FMT_SIZE, format, args);
  va_end(args);
  return out;
}
