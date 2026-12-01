#include <assert.h>
#include "tests.h"

#define CHARS(n) ((n) * FAKE_CHAR_WIDTH)
#define FONT 0
#define BIG_FONT 1

static void wraps_at_space(void)
{
  int used;
  fake_frame();
  assert(ui__break("hello world", CHARS(9), FONT, &used) == 5);
  assert(used == CHARS(5));
  assert(ui__next_line("hello world", 5) == 6);
  assert(ui__lines("hello world", CHARS(9), FONT) == 2);
  assert(ui__lines("hello world", CHARS(11), FONT) == 1);
}

static void breaks_long_word(void)
{
  int used;
  fake_frame();
  assert(ui__break("abcdefghij", CHARS(4), FONT, &used) == 4);
  assert(used == CHARS(4));
  assert(ui__lines("abcdefghij", CHARS(4), FONT) == 3);
  assert(ui__lines("ab abcdefghij", CHARS(4), FONT) == 4);
}

static void newline_breaks(void)
{
  int used;
  fake_frame();
  assert(ui__break("ab\ncd", CHARS(20), FONT, &used) == 2);
  assert(used == CHARS(2));
  assert(ui__next_line("ab\ncd", 2) == 3);
  assert(ui__lines("ab\ncd", CHARS(20), FONT) == 2);
  assert(ui__lines("ab\n\ncd", CHARS(20), FONT) == 3);
}

static void leading_space_is_kept(void)
{
  int used;
  fake_frame();
  assert(ui__break(" abcd", CHARS(4), FONT, &used) == 4);
  assert(used == CHARS(4));
}

static void empty_is_one_line(void)
{
  int used = -1;
  fake_frame();
  assert(ui__break("", CHARS(10), FONT, &used) == 0);
  assert(used == 0);
  assert(ui__lines("", CHARS(10), FONT) == 1);
}

static void trailing_newline_adds_no_line(void)
{
  fake_frame();
  assert(ui__lines("ab\n", CHARS(20), FONT) == 1);
  assert(ui__lines("\n", CHARS(20), FONT) == 1);
}

static void too_narrow_takes_one_char(void)
{
  int used;
  fake_frame();
  assert(ui__break("abc", 0, FONT, &used) == 1);
  assert(used == CHARS(1));
  assert(ui__lines("abc", 0, FONT) == 3);
}

static void scaled_font_is_wider(void)
{
  fake_frame();
  assert(ui__lines("abcd", CHARS(4), BIG_FONT) == 2);
  assert(ui__width("abcd", 4, BIG_FONT) == CHARS(8));
  assert(ui__width("abcd", 4, FONT) == CHARS(4));
}

void test_text(void)
{
  RUN(leading_space_is_kept);
  RUN(wraps_at_space);
  RUN(breaks_long_word);
  RUN(newline_breaks);
  RUN(empty_is_one_line);
  RUN(trailing_newline_adds_no_line);
  RUN(too_narrow_takes_one_char);
  RUN(scaled_font_is_wider);
}
