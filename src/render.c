#include <string.h>
#include "internal.h"
#ifdef UI_DEBUG
#undef NDEBUG
#include <debug.h>
#endif

#define DIRTY_MAX 24

static const ui_rect_t screen = {0, 0, UI_SCREEN_W, UI_SCREEN_H};
static ui_rect_t rects[DIRTY_MAX];

static uint8_t column_of(int x) { return (uint8_t)((unsigned)x / UI_TILE_W); }

static uint8_t row_of(int y) { return (uint8_t)((unsigned)y / UI_TILE_H); }

static void mark(const ui__cmd_t *head, const ui_rect_t *clip)
{
  int x0 = head->x > clip->x ? head->x : clip->x, y0 = head->y > clip->y ? head->y : clip->y;
  int x1 = head->x + head->w < clip->x + clip->w ? head->x + head->w : clip->x + clip->w;
  int y1 = head->y + head->h < clip->y + clip->h ? head->y + head->h : clip->y + clip->h;
  if (x0 >= x1 || y0 >= y1) return;
  uint8_t first = column_of(x0), columns = (uint8_t)(column_of(x1 - 1) - first + 1), top = row_of(y0);
  uint8_t rows = (uint8_t)(row_of(y1 - 1) - top + 1);
  uint8_t *row = ui__s.dirty + first;
  for (uint8_t skip = top; skip; skip--) row += UI_TILES_X;
  for (; rows; rows--, row += UI_TILES_X)
    for (uint8_t n = 0; n < columns; n++) row[n] = 1;
}

typedef unsigned __attribute__((may_alias)) word_t;

static bool same(const uint8_t *a, const uint8_t *b, uint8_t size)
{
  const word_t *left = (const word_t *)a, *right = (const word_t *)b;
  for (; size >= sizeof(word_t); size -= sizeof(word_t))
    if (*left++ != *right++) return false;
  a = (const uint8_t *)left;
  b = (const uint8_t *)right;
  while (size--)
    if (*a++ != *b++) return false;
  return true;
}

static bool same_rect(const ui_rect_t *a, const ui_rect_t *b)
{ return a->x == b->x && a->y == b->y && a->w == b->w && a->h == b->h; }

static void diff(const uint8_t *now, int now_used, const uint8_t *old, int old_used)
{
  ui_rect_t now_clip = screen, old_clip = screen;
  int at_now = 0, at_old = 0;
  while (at_now < now_used || at_old < old_used) {
    const ui__cmd_t *a = at_now < now_used ? (const ui__cmd_t *)(now + at_now) : NULL;
    const ui__cmd_t *b = at_old < old_used ? (const ui__cmd_t *)(old + at_old) : NULL;
    bool equal = a && b && a->size == b->size && same((const uint8_t *)a, (const uint8_t *)b, a->size) &&
                 same_rect(&now_clip, &old_clip);
    if (a) {
      if (!a->draw) now_clip = (ui_rect_t){a->x, a->y, a->w, a->h};
      else if (!equal) mark(a, &now_clip);
      at_now += a->size;
    }
    if (b) {
      if (!b->draw) old_clip = (ui_rect_t){b->x, b->y, b->w, b->h};
      else if (!equal) mark(b, &old_clip);
      at_old += b->size;
    }
  }
}

static void replay(const uint8_t *buffer, int used, const ui_rect_t *area, bool dim, int split)
{
  ui_rect_t clip = *area, stream = screen;
  const ui__cmd_t *head;
  for (int at = 0; at < used; at += head->size) {
    head = (const ui__cmd_t *)(buffer + at);
    ui_rect_t box = {head->x, head->y, head->w, head->h};
    if (!head->draw) {
      stream = box;
      clip = ui__intersect(&box, area);
      continue;
    }
    if (clip.w <= 0 || clip.h <= 0 || head->x >= clip.x + clip.w || head->y >= clip.y + clip.h ||
        head->x + head->w <= clip.x || head->y + head->h <= clip.y)
      continue;
    ui_rect_t visible = ui__intersect(&box, &clip);
    if (head->whole) visible = ui__intersect(&box, &stream);
    gfx_SetClipRegion(visible.x, visible.y, visible.x + visible.w, visible.y + visible.h);
    head->draw(head, &visible, dim || at < split);
  }
}

static bool touched(const ui__cmd_t *head, const ui_rect_t *clip)
{
  ui_rect_t box = {head->x, head->y, head->w, head->h}, visible = ui__intersect(&box, clip);
  if (ui__empty(&visible)) return false;
  for (int y = visible.y; y < visible.y + visible.h; y += UI_TILE_H)
    for (int x = visible.x; x < visible.x + visible.w; x += UI_TILE_W)
      if (ui__s.dirty[row_of(y) * UI_TILES_X + column_of(x)]) return true;
  return false;
}

void ui__spread(const uint8_t *buffer, int used)
{
  ui_rect_t clip = screen;
  for (const ui__cmd_t *head = (const ui__cmd_t *)buffer; (const uint8_t *)head < buffer + used;
       head = (const ui__cmd_t *)((const uint8_t *)head + head->size)) {
    if (!head->draw) clip = (ui_rect_t){head->x, head->y, head->w, head->h};
    else if (head->whole && touched(head, &clip)) mark(head, &clip);
  }
}

static uint8_t collect(void)
{
  uint8_t count = 0;
  const uint8_t *tile = ui__s.dirty;
  for (int y = 0; y < UI_SCREEN_H; y += UI_TILE_H) {
    for (int x = 0; x < UI_SCREEN_W; x += UI_TILE_W, tile++) {
      if (!*tile) continue;
      int start = x;
      while (x + UI_TILE_W < UI_SCREEN_W && tile[1]) {
        x += UI_TILE_W;
        tile++;
      }
      int w = x + UI_TILE_W - start;
      ui_rect_t *rect = rects;
      while (rect < rects + count && !(rect->x == start && rect->w == w && rect->y + rect->h == y)) rect++;
      if (rect < rects + count) rect->h += UI_TILE_H;
      else if (count < DIRTY_MAX) rects[count++] = (ui_rect_t){start, y, w, UI_TILE_H};
      else return UI_NONE;
    }
  }
  return count;
}

void ui__render(void)
{
  memset(ui__s.dirty, 0, sizeof ui__s.dirty);
  bool full = ui__s.full || ui__s.dim != ui__s.was_dim || ui__s.split != ui__s.was_split;
  if (!full) {
    diff(ui__s.base_now, ui__s.base_now_used, ui__s.base_old, ui__s.base_old_used);
    diff(ui__s.over_now, ui__s.over_now_used, ui__s.over_old, ui__s.over_old_used);
    if (ui__s.spread_hook) {
      ui__s.spread_hook(ui__s.base_now, ui__s.base_now_used);
      ui__s.spread_hook(ui__s.over_now, ui__s.over_now_used);
    }
  }
  uint8_t count = full ? UI_NONE : collect();
  if (count == UI_NONE) {
    rects[0] = screen;
    count = 1;
  }
#ifdef UI_DEBUG
  dbg_printf("frame base=%d over=%d rects=%d\n", ui__s.base_now_used, ui__s.over_now_used, count);
  for (uint8_t i = 0; i < count; i++) dbg_printf(" %d,%d %dx%d\n", rects[i].x, rects[i].y, rects[i].w, rects[i].h);
#endif
  for (uint8_t i = 0; i < count; i++) {
    ui__latch();
    replay(ui__s.base_now, ui__s.base_now_used, &rects[i], ui__s.dim, 0);
    replay(ui__s.over_now, ui__s.over_now_used, &rects[i], false, ui__s.split);
    gfx_BlitRectangle(gfx_buffer, (uint24_t)rects[i].x, (uint8_t)rects[i].y, (uint24_t)rects[i].w,
                      (uint24_t)rects[i].h);
  }
  uint8_t *page = ui__s.base_now;
  ui__s.base_now = ui__s.base_old;
  ui__s.base_old = page;
  page = ui__s.over_now;
  ui__s.over_now = ui__s.over_old;
  ui__s.over_old = page;
  ui__s.base_old_used = ui__s.base_now_used;
  ui__s.over_old_used = ui__s.over_now_used;
  ui__s.was_dim = ui__s.dim;
  ui__s.was_split = ui__s.split;
  ui__s.full = ui__s.overflow;
  ui__s.overflow = false;
  gfx_SetClipRegion(0, 0, UI_SCREEN_W, UI_SCREEN_H);
}

void ui__render_init(void)
{
  ui__s.base_now = ui__s.base[0];
  ui__s.base_old = ui__s.base[1];
  ui__s.over_now = ui__s.over[0];
  ui__s.over_old = ui__s.over[1];
  gfx_Begin();
  gfx_SetDrawBuffer();
  ui_palette(ui_palette_default, UI_ROLES);
  ui__text_setup();
  ui__s.font = UI_NONE;
  ui__s.full = true;
}

void ui_palette(const uint16_t *colors, uint8_t count)
{
  for (uint8_t slot = 1; slot < count && slot < UI_SLOTS; slot++) gfx_palette[UI_PALETTE_BASE + slot] = colors[slot];
}

void ui_set_color(uint8_t slot, uint16_t value)
{
  if (slot && slot < UI_SLOTS) gfx_palette[UI_PALETTE_BASE + slot] = value;
}

uint8_t ui_color(uint8_t slot) { return (uint8_t)(UI_PALETTE_BASE + slot); }
