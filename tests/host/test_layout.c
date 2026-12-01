#include <assert.h>
#include "tests.h"

#define ROW_H 14
#define TALL_H 20
#define SHORT_H 10
#define FIXED_W 50
#define AUTO_W 30
#define OVERRIDE_H 40

static bool same(ui_rect_t a, ui_rect_t b) { return a.x == b.x && a.y == b.y && a.w == b.w && a.h == b.h; }

static int left(void) { return ui_metrics.margin; }

static int right(void) { return UI_SCREEN_W - ui_metrics.margin; }

static int top(void) { return ui_metrics.margin; }

static void stacks_with_gap(void)
{
  fake_frame();
  int full = right() - left(), gap = ui_metrics.gap;
  assert(same(ui__place(0, ROW_H), (ui_rect_t){left(), top(), full, ROW_H}));
  assert(same(ui__place(0, TALL_H), (ui_rect_t){left(), top() + ROW_H + gap, full, TALL_H}));
  assert(ui__box()->y == top() + ROW_H + TALL_H + 2 * gap);
}

static void equal_columns(void)
{
  fake_frame();
  ui_columns(3, NULL);
  int gap = ui_metrics.gap, w = (right() - left() - 2 * gap) / 3;
  ui_rect_t a = ui__place(0, ROW_H), b = ui__place(0, ROW_H), c = ui__place(0, ROW_H);
  assert(same(a, (ui_rect_t){left(), top(), w, ROW_H}));
  assert(same(b, (ui_rect_t){left() + w + gap, top(), w, ROW_H}));
  assert(same(c, (ui_rect_t){left() + 2 * (w + gap), top(), right() - left() - 2 * (w + gap), ROW_H}));
}

static void fixed_then_fill(void)
{
  static const int widths[] = {FIXED_W, UI_FILL};
  fake_frame();
  ui_columns(2, widths);
  ui_rect_t a = ui__place(0, ROW_H), b = ui__place(0, ROW_H);
  int x = left() + FIXED_W + ui_metrics.gap;
  assert(same(a, (ui_rect_t){left(), top(), FIXED_W, ROW_H}));
  assert(same(b, (ui_rect_t){x, top(), right() - x, ROW_H}));
}

static void fill_before_fixed_reserves_it(void)
{
  static const int widths[] = {UI_FILL, FIXED_W};
  fake_frame();
  ui_columns(2, widths);
  ui_rect_t a = ui__place(0, ROW_H), b = ui__place(0, ROW_H);
  assert(a.w == right() - left() - FIXED_W - ui_metrics.gap);
  assert(same(b, (ui_rect_t){right() - FIXED_W, top(), FIXED_W, ROW_H}));
}

static void auto_then_fill(void)
{
  static const int widths[] = {UI_AUTO, UI_FILL};
  fake_frame();
  ui_columns(2, widths);
  ui_rect_t a = ui__place(AUTO_W, ROW_H), b = ui__place(AUTO_W, ROW_H);
  int x = left() + AUTO_W + ui_metrics.gap;
  assert(same(a, (ui_rect_t){left(), top(), AUTO_W, ROW_H}));
  assert(same(b, (ui_rect_t){x, top(), right() - x, ROW_H}));
}

static void wraps_onto_new_row(void)
{
  fake_frame();
  ui_columns(2, NULL);
  ui_rect_t a = ui__place(0, ROW_H);
  ui__place(0, ROW_H);
  ui_rect_t c = ui__place(0, ROW_H);
  assert(c.x == a.x && c.w == a.w);
  assert(c.y == top() + ROW_H + ui_metrics.gap);
}

static void row_is_tallest_widget(void)
{
  fake_frame();
  ui_columns(3, NULL);
  ui__place(0, SHORT_H);
  ui__place(0, TALL_H);
  ui__place(0, SHORT_H);
  assert(ui__place(0, ROW_H).y == top() + TALL_H + ui_metrics.gap);
}

static void single_column_flushes_partial_row(void)
{
  fake_frame();
  ui_columns(3, NULL);
  ui__place(0, TALL_H);
  ui_columns(1, NULL);
  assert(same(ui__place(0, ROW_H), (ui_rect_t){left(), top() + TALL_H + ui_metrics.gap, right() - left(), ROW_H}));
}

static void height_overrides_once(void)
{
  fake_frame();
  ui_height(OVERRIDE_H);
  assert(ui__place(0, ROW_H).h == OVERRIDE_H);
  ui_rect_t next = ui__place(0, ROW_H);
  assert(next.h == ROW_H);
  assert(next.y == top() + OVERRIDE_H + ui_metrics.gap);
}

void test_layout(void)
{
  RUN(stacks_with_gap);
  RUN(equal_columns);
  RUN(fixed_then_fill);
  RUN(fill_before_fixed_reserves_it);
  RUN(auto_then_fill);
  RUN(wraps_onto_new_row);
  RUN(row_is_tallest_widget);
  RUN(single_column_flushes_partial_row);
  RUN(height_overrides_once);
}
