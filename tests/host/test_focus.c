#include <assert.h>
#include <string.h>
#include "tests.h"

#define GRID_COLUMNS 3
#define GRID_ROWS 2
#define CELL_W 100
#define CELL_H 16
#define CELL_GAP 4
#define STACK_H 14
#define STACK_GAP 3
#define SEED 0x1234u

enum { TOP_LEFT = 1, TOP_MIDDLE, TOP_RIGHT, BOTTOM_LEFT, BOTTOM_MIDDLE, BOTTOM_RIGHT };
enum { WIDE = 1, NARROW_RIGHT, HALF_LEFT };

static void grid(void)
{
  fake_frame();
  for (int row = 0; row < GRID_ROWS; row++)
    for (int column = 0; column < GRID_COLUMNS; column++) {
      ui_rect_t rect = {column * (CELL_W + CELL_GAP), row * (CELL_H + CELL_GAP), CELL_W, CELL_H};
      ui__focusable((unsigned)(row * GRID_COLUMNS + column + 1), &rect);
    }
}

static void stack(void)
{
  fake_frame();
  ui__focusable(WIDE, &(ui_rect_t){0, 0, UI_SCREEN_W, STACK_H});
  ui__focusable(NARROW_RIGHT, &(ui_rect_t){UI_SCREEN_W - CELL_W, STACK_H + STACK_GAP, CELL_W, STACK_H});
  ui__focusable(HALF_LEFT, &(ui_rect_t){0, 2 * (STACK_H + STACK_GAP), UI_SCREEN_W / 2, STACK_H});
}

static unsigned move(unsigned from, uint8_t key)
{
  ui__s.focus = from;
  ui__s.key = key;
  ui__navigate();
  return ui__s.focus;
}

static void grid_moves(void)
{
  grid();
  assert(move(TOP_LEFT, sk_Down) == BOTTOM_LEFT);
  assert(ui__s.key == 0);
  assert(move(BOTTOM_LEFT, sk_Right) == BOTTOM_MIDDLE);
  assert(move(BOTTOM_MIDDLE, sk_Up) == TOP_MIDDLE);
  assert(move(TOP_MIDDLE, sk_Left) == TOP_LEFT);
  assert(move(TOP_MIDDLE, sk_Right) == TOP_RIGHT);
  assert(move(BOTTOM_RIGHT, sk_Up) == TOP_RIGHT);
}

static void grid_edges_keep_focus_and_key(void)
{
  static const struct {
    unsigned from;
    uint8_t key;
  } edges[] = {{TOP_LEFT, sk_Up}, {TOP_LEFT, sk_Left}, {BOTTOM_RIGHT, sk_Down}, {BOTTOM_RIGHT, sk_Right}};
  grid();
  for (size_t i = 0; i < sizeof edges / sizeof edges[0]; i++) {
    assert(move(edges[i].from, edges[i].key) == edges[i].from);
    assert(ui__s.key == edges[i].key);
  }
}

static void stack_moves(void)
{
  stack();
  assert(move(WIDE, sk_Down) == NARROW_RIGHT);
  assert(move(NARROW_RIGHT, sk_Down) == HALF_LEFT);
  assert(move(HALF_LEFT, sk_Up) == WIDE);
  assert(move(NARROW_RIGHT, sk_Up) == WIDE);
  assert(move(NARROW_RIGHT, sk_Right) == NARROW_RIGHT);
  assert(ui__s.key == sk_Right);
  assert(move(WIDE, sk_Up) == WIDE);
  assert(ui__s.key == sk_Up);
}

static void right_skips_wider_row_above(void)
{
  stack();
  assert(move(HALF_LEFT, sk_Right) == NARROW_RIGHT);
}

static void taken_arrow_stays_with_widget(void)
{
  grid();
  ui__s.focusables[0].takes = UI__TAKE_SIDES;
  assert(move(TOP_LEFT, sk_Right) == TOP_LEFT);
  assert(ui__s.key == sk_Right);
  assert(move(TOP_LEFT, sk_Down) == BOTTOM_LEFT);
}

static void hash_is_stable(void)
{
  assert(ui__hash(SEED, "abc", 3) == ui__hash(SEED, "abc", 3));
  assert(ui__hash(SEED, "", 0) == SEED);
}

static void hash_sees_changes(void)
{
  unsigned base = ui__hash(SEED, "abcd", 4);
  assert(ui__hash(SEED, "abce", 4) != base);
  assert(ui__hash(SEED, "bacd", 4) != base);
  assert(ui__hash(SEED, "abdc", 4) != base);
  assert(ui__hash(SEED + 1, "abcd", 4) != base);
}

void test_focus(void)
{
  RUN(grid_moves);
  RUN(grid_edges_keep_focus_and_key);
  RUN(stack_moves);
  RUN(right_skips_wider_row_above);
  RUN(taken_arrow_stays_with_widget);
  RUN(hash_is_stable);
  RUN(hash_sees_changes);
}
