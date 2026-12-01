#include <ui.h>

#define ARRAY_LEN(array) (sizeof(array) / sizeof((array)[0]))
#define LIST_ROWS 12
#define LIST_HEIGHT 52
#define ROW_HEIGHT 12
#define NOTES_HEIGHT 36
#define CANVAS_HEIGHT 20
#define LEVEL_MAX 10
#define COUNT_MAX 99
#define PROGRESS_DONE 3
#define PROGRESS_TOTAL 4
#define BAR_STEP 8

static const char *const softkeys[UI_SOFTKEYS] = {"Modal", "Menu", "Toast", "Message", "Quit"};
static const char *const tabs[] = {"One", "Two", "Three"};
static const char *const sizes[] = {"Small", "Medium", "Large"};
static const char *const items[] = {"Open", "Rename", "Delete"};
static const char *const headings[] = {"Name", "Size"};
static const int widths[] = {UI_FILL, 48};
static const uint8_t glyph_star[] = {0x10, 0x10, 0x38, 0xFE, 0x7C, 0x38, 0x6C, 0x44};

static struct {
  bool check, toggle, modal, menu, message;
  uint8_t radio, choice, select, tab;
  int level, count;
  char name[16], notes[96];
  ui_scroll_t page, notes_scroll;
  ui_list_t list;
} state = {.check = true, .level = 4, .count = 7, .name = "CEUI", .notes = "Two lines\nof notes"};

static void bars(ui_rect_t area, void *context)
{
  (void)context;
  for (int x = 0; x < area.w; x += BAR_STEP) {
    gfx_SetColor(ui_color(x / BAR_STEP % 2 ? UI_ACCENT : UI_LINE));
    gfx_FillRectangle(area.x + x, area.y, BAR_STEP, area.h);
  }
}

static void text_widgets(void)
{
  ui_heading("Text");
  ui_text("Wrapped text keeps words whole and breaks a word only when it is wider than the line.");
  ui_caption("A caption is muted.");
  ui_label("A label stays on one line and ends with an ellipsis when it does not fit");
  ui_separator();
}

static void buttons(void)
{
  ui_heading("Buttons");
  ui_columns(3, NULL);
  ui_button("First");
  ui_button("Second");
  ui_enabled(false);
  ui_button("Off");
  ui_enabled(true);
  ui_columns(3, NULL);
  ui_icon_button(glyph_star, "Star");
  ui_icon_button(glyph_star, "Moon");
  ui_icon_button(glyph_star, "Sun");
  ui_columns(1, NULL);
}

static void values(void)
{
  ui_heading("Values");
  ui_check("Check box", &state.check);
  ui_columns(2, NULL);
  ui_radio("Left", &state.radio, 0);
  ui_radio("Right", &state.radio, 1);
  ui_columns(1, NULL);
  ui_toggle("Toggle", &state.toggle);
  ui_choice("Choice", &state.choice, sizes, ARRAY_LEN(sizes));
  ui_select("Select", &state.select, sizes, ARRAY_LEN(sizes));
  ui_slider("Slider", &state.level, 0, LEVEL_MAX, 1);
  ui_number("Number", &state.count, 0, COUNT_MAX);
  ui_progress(PROGRESS_DONE, PROGRESS_TOTAL);
  ui_input("Input", state.name, sizeof state.name, 0);
  ui_textarea(state.notes, sizeof state.notes, &state.notes_scroll, NOTES_HEIGHT);
}

static void containers(void)
{
  ui_heading("Containers");
  ui_tabs(&state.tab, tabs, ARRAY_LEN(tabs));
  ui_panel_begin("Panel");
  ui_text(ui_fmt("Tab %u is active.", state.tab + 1));
  ui_panel_end();
  ui_header(headings, widths, ARRAY_LEN(widths));
  ui_list_begin(&state.list, LIST_ROWS, ROW_HEIGHT, LIST_HEIGHT);
  ui_columns(ARRAY_LEN(widths), widths);
  for (int i; ui_list_next(&state.list, &i);) {
    ui_label(ui_fmt("Row %d", i));
    ui_label(ui_fmt("%d", i * i));
  }
  ui_list_end(&state.list);
  ui_canvas(CANVAS_HEIGHT, bars, NULL, 0);
}

static void overlays(int key)
{
  if (key == UI_F1) state.modal = true;
  if (key == UI_F2) state.menu = true;
  if (key == UI_F3) ui_toast("A toast for two seconds.");
  if (key == UI_F4) state.message = true;
  if (ui_modal_begin(&state.modal, "Modal")) {
    ui_text("A modal dims the screen below it.");
    if (ui_button("Close")) state.modal = false;
    ui_modal_end();
  }
  ui_menu(&state.menu, items, ARRAY_LEN(items));
  ui_message(&state.message, "Message", "A message has one button.");
}

int main(void)
{
  ui_init();
  while (ui_frame()) {
    int key = ui_softkeys(softkeys);
    if (key == UI_F5) ui_quit();
    ui_titlebar("Gallery", "CEUI");
    ui_scroll_begin(&state.page, UI_FILL);
    text_widgets();
    buttons();
    values();
    containers();
    ui_scroll_end();
    overlays(key);
  }
  ui_exit();
  return 0;
}
