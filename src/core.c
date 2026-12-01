#include <string.h>
#include "internal.h"

#define ROOT_ID 0x5A17u

ui__state_t ui__s;

static const ui_rect_t screen = {0, 0, UI_SCREEN_W, UI_SCREEN_H};

unsigned ui__hash(unsigned seed, const void *data, size_t size)
{
  const uint8_t *bytes = data;
  uint8_t a = (uint8_t)seed, b = (uint8_t)(seed >> 8), c = (uint8_t)(seed >> 16);
  while (size--) {
    a += *bytes++;
    b += a;
    c += b;
  }
  return a | (unsigned)b << 8 | (unsigned)c << 16;
}

unsigned ui__id(const void *key, size_t size)
{
  unsigned seed = ui__box()->id;
  if (!ui__s.has_next_id) return ui__hash(seed, key, size);
  ui__s.has_next_id = false;
  return ui__hash(seed, &ui__s.next_id, sizeof ui__s.next_id);
}

void ui__request_frame(void) { ui__s.rerun = true; }

bool ui__take(uint8_t key)
{
  if (!key || ui__s.key != key) return false;
  ui__s.key = 0;
  ui__request_frame();
  return true;
}

bool ui__active(unsigned id) { return id == ui__s.focus && ui__box()->layer == ui__s.top_layer && ui__s.enabled; }

const ui_style_t *ui__style(const ui_style_t *part)
{
  const ui_style_t *style = ui__s.next_style ? ui__s.next_style : part;
  ui__s.next_style = NULL;
  return style;
}

uint8_t ui__state(bool focused, bool active, bool on)
{
  if (!ui__s.enabled) return UI_DISABLED;
  if (active) return UI_ACTIVE;
  if (focused) return UI_FOCUS;
  return on ? UI_ON : UI_NORMAL;
}

static void finish_edit(void)
{
  if (ui__s.edit_value) {
    if (*ui__s.edit_value < ui__s.edit_min) *ui__s.edit_value = ui__s.edit_min;
    if (*ui__s.edit_value > ui__s.edit_max) *ui__s.edit_value = ui__s.edit_max;
  }
  ui__s.edit_value = NULL;
  ui__s.edit_id = 0;
}

static void begin_frame(void)
{
  ui__s.key = ui__s.event;
  ui__s.focus_set = false;
  if (ui__s.layers == ui__s.top_layer) ui__navigate();
  ui__s.in_frame = true;
  ui__s.base_now_used = ui__s.over_now_used = 0;
  ui__s.overlay = ui__s.dim = ui__s.wake = false;
  ui__s.split = 0;
  ui__s.focusable_count = ui__s.scroll_count = 0;
  ui__s.top_layer = ui__s.layers;
  ui__s.layers = ui__s.lost = 0;
  ui__s.enabled = true;
  ui__s.next_h = 0;
  ui__s.has_next_id = ui__s.focus_next = ui__s.last_focused = false;
  ui__s.next_style = NULL;
  ui__s.focus_rect = (ui_rect_t){UI_SCREEN_W / 2, UI_SCREEN_H / 2, 0, 0};
  if (ui__s.edit_id && ui__s.edit_id != ui__s.focus) finish_edit();
  ui__s.depth = 0;
  ui__s.clip = screen;

  ui__box_t *root = ui__push(UI__ROOT, &screen, ROOT_ID);
  int margin = ui_metrics.margin;
  root->left = margin;
  root->width = UI_SCREEN_W - 2 * margin;
  root->y = root->top = margin;
  root->bottom = UI_SCREEN_H - margin;
  root->fg = ui__resolve(&ui_style_screen, UI_NORMAL, 1);
  ui__frame(&screen, &ui_style_screen, UI_NORMAL);
}

static void end_frame(void)
{
  while (ui__s.depth > 1) ui__pop();
  ui__flush_row(ui__box());
  if (ui__s.toast_hook) ui__s.toast_hook();
  ui__s.focus_moved = false;
  if (ui__navigate()) ui__request_frame();
  ui__settle_focus();
  ui__render();
  ui__s.in_frame = false;
}

static bool due(unsigned long now, unsigned long at) { return (long)(now - at) >= 0; }

static void wait_event(void)
{
  ui__s.event = 0;
  if (ui__s.rerun && ui__s.reruns < UI_MAX_RERUNS) {
    ui__s.rerun = false;
    ui__s.reruns++;
    return;
  }
  ui__s.rerun = false;
  for (;;) {
    uint8_t key = ui__poll();
    unsigned long now = ui_ms();
    if (key) {
      ui__s.event = key;
      ui__s.reruns = 0;
      return;
    }
    if (ui__s.wake && due(now, ui__s.wake_at)) return;
    if (ui__s.toast[0] && due(now, ui__s.toast_until)) {
      ui__s.toast[0] = '\0';
      return;
    }
  }
}

void ui_init(void)
{
  memset(&ui__s, 0, sizeof ui__s);
  ui__render_init();
  ui__input_init();
  ui__s.rerun = true;
}

void ui_exit(void)
{
  ui__s.in_frame = false;
  ui__input_exit();
  gfx_End();
}

bool ui_frame(void)
{
  if (ui__s.in_frame) end_frame();
  if (ui__s.quit) return false;
  wait_event();
  begin_frame();
  return true;
}

void ui_quit(void) { ui__s.quit = true; }

void ui_invalidate(void) { ui__s.full = true; }

void ui_wake(unsigned ms)
{
  unsigned long at = ui_ms() + ms;
  if (!ui__s.wake || due(ui__s.wake_at, at)) ui__s.wake_at = at;
  ui__s.wake = true;
}

uint8_t ui_key(void) { return ui__s.key; }

bool ui_key_pressed(uint8_t key) { return ui__take(key); }

void ui_listen(void) { ui__latch(); }

void ui_next_id(int id)
{
  ui__s.next_id = id;
  ui__s.has_next_id = true;
}

void ui_enabled(bool enabled) { ui__s.enabled = enabled; }

void ui_focus_here(void) { ui__s.focus_here = true; }

bool ui_focused(void) { return ui__s.last_focused; }

void ui_next_style(const ui_style_t *style) { ui__s.next_style = style; }
