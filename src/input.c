#include <keypadc.h>
#include <string.h>
#include <sys/timers.h>
#include "internal.h"

#define GROUP_FIRST 1
#define GROUP_LAST 7
#define KEYS_PER_GROUP 8
#define TICKS_PER_SECOND 32768UL
#define MS_PER_SECOND 1000UL
#define TIMER 1
#define LETTER_KEYS 0x30

#define QUEUE 4

static uint8_t held[GROUP_LAST + 1];
static uint8_t queue[QUEUE], queued, saved_mode;
static uint8_t repeat_key, repeat_group, repeat_mask;
static unsigned long repeat_at;

static const char letters[LETTER_KEYS] = {
    [sk_Add] = '"',  [sk_Sub] = 'w',   [sk_Mul] = 'r', [sk_Div] = 'm',    [sk_Power] = 'h',  [sk_Chs] = '?',
    [sk_3] = 0,      [sk_6] = 'v',     [sk_9] = 'q',   [sk_RParen] = 'l', [sk_Tan] = 'g',    [sk_DecPnt] = ':',
    [sk_2] = 'z',    [sk_5] = 'u',     [sk_8] = 'p',   [sk_LParen] = 'k', [sk_Cos] = 'f',    [sk_Prgm] = 'c',
    [sk_0] = ' ',    [sk_1] = 'y',     [sk_4] = 't',   [sk_7] = 'o',      [sk_Comma] = 'j',  [sk_Sin] = 'e',
    [sk_Apps] = 'b', [sk_Store] = 'x', [sk_Ln] = 's',  [sk_Log] = 'n',    [sk_Square] = 'i', [sk_Recip] = 'd',
    [sk_Math] = 'a',
};

static const char numbers[LETTER_KEYS] = {
    [sk_Add] = '+',    [sk_Sub] = '-', [sk_Mul] = '*', [sk_Div] = '/', [sk_Power] = '^',
    [sk_Chs] = '-',    [sk_3] = '3',   [sk_6] = '6',   [sk_9] = '9',   [sk_RParen] = ')',
    [sk_DecPnt] = '.', [sk_2] = '2',   [sk_5] = '5',   [sk_8] = '8',   [sk_LParen] = '(',
    [sk_0] = '0',      [sk_1] = '1',   [sk_4] = '4',   [sk_7] = '7',   [sk_Comma] = ',',
};

unsigned long ui_ms(void)
{
  unsigned long ticks = timer_Get(TIMER);
  return ticks / TICKS_PER_SECOND * MS_PER_SECOND + ticks % TICKS_PER_SECOND * MS_PER_SECOND / TICKS_PER_SECOND;
}

static void scan(uint8_t *keys)
{
  for (uint8_t group = GROUP_FIRST; group <= GROUP_LAST; group++) keys[group] = (uint8_t)kb_Data[group];
}

void ui__input_init(void)
{
  timer_Disable(TIMER);
  timer_Set(TIMER, 0);
  timer_Enable(TIMER, TIMER_32K, TIMER_NOINT, TIMER_UP);
  saved_mode = kb_GetMode();
  kb_SetMode(MODE_3_CONTINUOUS);
  scan(held);
  repeat_key = queued = 0;
}

static bool any_key(void)
{
  uint8_t keys[GROUP_LAST + 1];
  scan(keys);
  for (uint8_t group = GROUP_FIRST; group <= GROUP_LAST; group++)
    if (keys[group]) return true;
  return false;
}

void ui__input_exit(void)
{
  while (any_key()) continue;
  kb_SetMode(saved_mode);
  timer_Disable(TIMER);
}

static bool repeats(uint8_t key) { return (key >= sk_Down && key <= sk_Up) || key == sk_Del; }

void ui__latch(void)
{
  uint8_t keys[GROUP_LAST + 1];
  scan(keys);
  for (uint8_t group = GROUP_FIRST; group <= GROUP_LAST; group++) {
    held[group] &= keys[group];
    uint8_t fresh = keys[group] & (uint8_t)~held[group];
    for (uint8_t bit = 0; fresh && queued < QUEUE; bit++) {
      uint8_t mask = (uint8_t)(1 << bit);
      if (!(fresh & mask)) continue;
      fresh &= (uint8_t)~mask;
      held[group] |= mask;
      uint8_t key = (uint8_t)((GROUP_LAST - group) * KEYS_PER_GROUP + bit + 1);
      queue[queued++] = key;
      repeat_key = repeats(key) ? key : 0;
      repeat_group = group;
      repeat_mask = mask;
      repeat_at = ui_ms() + UI_REPEAT_DELAY_MS;
    }
  }
}

uint8_t ui__poll(void)
{
  ui__latch();
  if (queued) {
    uint8_t key = queue[0];
    queued--;
    for (uint8_t i = 0; i < queued; i++) queue[i] = queue[i + 1];
    return key;
  }
  if (!repeat_key || !((uint8_t)kb_Data[repeat_group] & repeat_mask)) {
    repeat_key = 0;
    return 0;
  }
  unsigned long now = ui_ms();
  if ((long)(now - repeat_at) < 0) return 0;
  repeat_at = now + UI_REPEAT_MS;
  return repeat_key;
}

char ui__key_char(uint8_t key, uint8_t mode)
{
  if (key >= LETTER_KEYS) return 0;
  if (mode == UI__MODE_NUMBER) return numbers[key];
  char c = letters[key];
  if (mode == UI__MODE_UPPER && c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
  return c;
}
