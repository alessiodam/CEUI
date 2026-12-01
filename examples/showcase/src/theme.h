#ifndef TOUR_THEME_H
#define TOUR_THEME_H

#include <stdbool.h>
#include <stdint.h>
#include <ui_theme.h>

enum { SLOT_GOLD = UI_ROLES, SLOT_COUNT };
enum { ACCENT_BLUE, ACCENT_GREEN, ACCENT_ORANGE, ACCENT_PINK, ACCENT_CUSTOM, ACCENT_COUNT };

extern const char *const accent_names[ACCENT_COUNT];

extern const ui_style_t style_primary, style_danger, style_card, style_large, style_quote, style_center;
extern const ui_style_t style_number, style_display, style_flat, style_outline, style_bevel, style_pill, style_gold;

extern bool theme_dark;
extern uint8_t theme_accent;
extern int custom_red, custom_green, custom_blue;

void theme_apply(void);

#endif
