#include <assert.h>
#include <string.h>
#include "tests.h"

#define SMALL 4

static size_t format(char *out, size_t size, const char *text, ...)
{
  va_list args;
  va_start(args, text);
  size_t n = ui__format(out, size, text, args);
  va_end(args);
  return n;
}

static void strings_and_chars(void) { assert(!strcmp(ui_fmt("[%s|%c|%s]", "ab", 'z', ""), "[ab|z|]")); }

static void signed_decimal(void)
{
  assert(!strcmp(ui_fmt("%d %d %d", 0, 42, -42), "0 42 -42"));
  assert(!strcmp(ui_fmt("%d", -2147483647 - 1), "-2147483648"));
}

static void unsigned_and_hex(void)
{ assert(!strcmp(ui_fmt("%u %x %x", 65535u, 255u, 0xdeadbeefu), "65535 ff deadbeef")); }

static void long_values(void)
{
  assert(
      !strcmp(ui_fmt("%ld %ld %lu", 123456789L, -2147483647L - 1, 4294967295UL), "123456789 -2147483648 4294967295"));
}

static void percent(void) { assert(!strcmp(ui_fmt("100%%"), "100%")); }

static void truncates_to_size(void)
{
  char out[SMALL];
  assert(format(out, sizeof out, "hello") == 5);
  assert(!strcmp(out, "hel"));
  assert(format(out, sizeof out, "%d", -12345) == 6);
  assert(!strcmp(out, "-12"));
  assert(format(out, 1, "abc") == 3);
  assert(out[0] == '\0');
}

static void zero_size_writes_nothing(void)
{
  char out[SMALL] = "xyz";
  assert(format(out, 0, "abc") == 3);
  assert(!strcmp(out, "xyz"));
}

static void slots_rotate(void)
{
  ui__s.fmt_slot = 0;
  const char *first = ui_fmt("%d", 0);
  const char *slots[UI_FMT_SLOTS] = {first};
  for (int i = 1; i < UI_FMT_SLOTS; i++) {
    slots[i] = ui_fmt("%d", i);
    for (int j = 0; j < i; j++) assert(slots[i] != slots[j]);
  }
  assert(!strcmp(first, "0"));
  assert(ui_fmt("again") == first);
  assert(!strcmp(first, "again"));
  assert(!strcmp(slots[1], "1"));
}

void test_format(void)
{
  RUN(strings_and_chars);
  RUN(signed_decimal);
  RUN(unsigned_and_hex);
  RUN(long_values);
  RUN(percent);
  RUN(truncates_to_size);
  RUN(zero_size_writes_nothing);
  RUN(slots_rotate);
}
