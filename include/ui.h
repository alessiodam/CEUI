#ifndef UI_H
#define UI_H

#include <graphx.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <ti/getcsc.h>
#include <ui_theme.h>

#define UI_FILL (-1)
#define UI_AUTO 0

enum { UI_F1, UI_F2, UI_F3, UI_F4, UI_F5, UI_SOFTKEYS };
enum { UI_PENDING = -1, UI_NO, UI_YES };
enum { UI_INPUT_UPPER = 1, UI_INPUT_NUMERIC = 2, UI_INPUT_SECRET = 4 };

typedef struct {
  int x, y, w, h;
} ui_rect_t;

typedef struct {
  int y, content;
} ui_scroll_t;

typedef struct {
  int selected, top;
} ui_list_t;

typedef void (*ui_draw_fn)(ui_rect_t area, void *context);

void ui_init(void);
void ui_exit(void);
bool ui_frame(void);
void ui_quit(void);
void ui_invalidate(void);
void ui_wake(unsigned ms);
unsigned long ui_ms(void);

uint8_t ui_key(void);
bool ui_key_pressed(uint8_t key);
void ui_listen(void);

void ui_next_id(int id);
void ui_enabled(bool enabled);
void ui_focus_here(void);
bool ui_focused(void);
void ui_next_style(const ui_style_t *style);
const char *ui_fmt(const char *format, ...);

void ui_palette(const uint16_t *colors, uint8_t count);
void ui_set_color(uint8_t slot, uint16_t color);
uint8_t ui_color(uint8_t slot);

void ui_columns(uint8_t count, const int *widths);
void ui_height(int h);
void ui_space(int h);
void ui_separator(void);
void ui_panel_begin(const char *title);
void ui_panel_end(void);
void ui_scroll_begin(ui_scroll_t *scroll, int h);
void ui_scroll_end(void);

void ui_titlebar(const char *title, const char *right);
int ui_softkeys(const char *const *labels);
bool ui_tabs(uint8_t *active, const char *const *labels, uint8_t count);

void ui_heading(const char *text);
void ui_text(const char *text);
void ui_caption(const char *text);
void ui_label(const char *text);

bool ui_button(const char *label);
bool ui_icon_button(const uint8_t *glyph, const char *label);
bool ui_check(const char *label, bool *on);
bool ui_toggle(const char *label, bool *on);
bool ui_radio(const char *label, uint8_t *value, uint8_t option);
bool ui_choice(const char *label, uint8_t *value, const char *const *options, uint8_t count);
bool ui_select(const char *label, uint8_t *value, const char *const *options, uint8_t count);
bool ui_slider(const char *label, int *value, int min, int max, int step);
bool ui_number(const char *label, int *value, int min, int max);
void ui_progress(unsigned long done, unsigned long total);
void ui_spinner(void);
bool ui_input(const char *label, char *text, size_t size, uint8_t flags);
bool ui_textarea(char *text, size_t size, ui_scroll_t *scroll, int h);

void ui_list_begin(ui_list_t *list, int count, int row_h, int h);
bool ui_list_next(ui_list_t *list, int *index);
int ui_list_end(ui_list_t *list);
void ui_header(const char *const *labels, const int *widths, uint8_t count);

bool ui_modal_begin(bool *open, const char *title);
void ui_modal_end(void);
void ui_message(bool *open, const char *title, const char *text);
int ui_confirm(bool *open, const char *title, const char *text, const char *yes);
int ui_menu(bool *open, const char *const *items, uint8_t count);
void ui_toast(const char *text);

void ui_image(const gfx_sprite_t *sprite, uint8_t scale);
void ui_canvas(int h, ui_draw_fn draw, void *context, unsigned version);

#endif
