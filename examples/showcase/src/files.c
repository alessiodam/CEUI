#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "screens.h"
#include "theme.h"

#define FILE_COUNT 500
#define NAME_SIZE 9
#define ROW_HEIGHT 14
#define SIZE_MINIMUM 12U
#define SIZE_MULTIPLIER 7919U
#define SIZE_RANGE 60000U
#define TYPE_COLUMN 64
#define SIZE_COLUMN 56

enum { TYPE_PROGRAM, TYPE_APPVAR, TYPE_LIST, TYPE_COUNT };
enum { SORT_NAME, SORT_SIZE, SORT_TYPE, SORT_COUNT };
enum { ACTION_OPEN, ACTION_RENAME, ACTION_DELETE, ACTION_COUNT };

typedef struct {
  char name[NAME_SIZE];
  uint16_t size;
  uint8_t type;
} file_t;

static const char *const type_names[TYPE_COUNT] = {"Program", "Appvar", "List"};
static const char *const sort_names[SORT_COUNT] = {"Name", "Size", "Type"};
static const char *const action_names[ACTION_COUNT] = {"Open", "Rename", "Delete"};
static const char *const headings[] = {"Name", "Type", "Size"};
static const int widths[] = {UI_FILL, TYPE_COLUMN, SIZE_COLUMN};

static file_t files[FILE_COUNT];
static int count;
static uint8_t sort;
static ui_list_t list;
static bool ready, menu_open, rename_open, delete_open, problem_open;
static char new_name[NAME_SIZE];

static void make_files(void)
{
  for (int i = 0; i < FILE_COUNT; i++) {
    file_t *file = &files[i];
    file->type = (uint8_t)(i % TYPE_COUNT);
    file->size = (uint16_t)(SIZE_MINIMUM + (unsigned)i * SIZE_MULTIPLIER % SIZE_RANGE);
    strcpy(file->name, ui_fmt("%s%d", file->type == TYPE_LIST ? "L" : "FILE", i));
  }
  count = FILE_COUNT;
  ready = true;
}

static int compare(const void *a, const void *b)
{
  const file_t *left = a, *right = b;

  ui_listen();

  if (sort == SORT_SIZE) return (int)left->size - (int)right->size;
  if (sort == SORT_TYPE && left->type != right->type) return left->type - right->type;
  return strcmp(left->name, right->name);
}

static bool valid_name(const char *name)
{
  if (!isupper((unsigned char)name[0])) return false;
  for (; *name; name++)
    if (!isupper((unsigned char)*name) && !isdigit((unsigned char)*name)) return false;
  return true;
}

static void table(void)
{
  if (ui_choice("Sort by", &sort, sort_names, SORT_COUNT)) qsort(files, (size_t)count, sizeof files[0], compare);
  ui_caption(ui_fmt("%d files", count));
  ui_header(headings, widths, ARRAY_LEN(widths));
  ui_list_begin(&list, count, ROW_HEIGHT, UI_FILL);
  ui_columns(ARRAY_LEN(widths), widths);
  for (int i; ui_list_next(&list, &i);) {
    ui_label(files[i].name);
    ui_label(type_names[files[i].type]);
    ui_next_style(&style_number);
    ui_label(ui_fmt("%u", files[i].size));
  }
  if (ui_list_end(&list) >= 0) menu_open = true;
}

static void file_menu(void)
{
  file_t *file = &files[list.selected];
  int action = ui_menu(&menu_open, action_names, ACTION_COUNT);

  if (action == ACTION_OPEN) ui_toast(ui_fmt("%s holds %u bytes.", file->name, file->size));
  if (action == ACTION_RENAME) {
    strcpy(new_name, file->name);
    rename_open = true;
  }
  if (action == ACTION_DELETE) delete_open = true;
}

static void rename_dialog(void)
{
  if (!ui_modal_begin(&rename_open, "Rename")) return;
  ui_text("A name starts with a letter and holds up to 8 letters and digits.");
  bool submit = ui_input("Name", new_name, sizeof new_name, UI_INPUT_UPPER);
  ui_columns(2, NULL);
  if (ui_button("Cancel")) rename_open = false;
  ui_next_style(&style_primary);
  if (ui_button("Rename")) submit = true;
  if (submit && valid_name(new_name)) {
    strcpy(files[list.selected].name, new_name);
    rename_open = false;
    ui_toast("Renamed.");
  } else if (submit) {
    problem_open = true;
  }
  ui_modal_end();
  ui_message(&problem_open, "Rename", "That name does not work. Start with a letter and use only letters and digits.");
}

static void delete_dialog(void)
{
  file_t *file = &files[list.selected];
  int answer = ui_confirm(&delete_open, "Delete", ui_fmt("Delete %s? This cannot be undone.", file->name), "Delete");

  if (answer != UI_YES) return;
  memmove(file, file + 1, (size_t)(count - list.selected - 1) * sizeof *file);
  count--;
  if (list.selected >= count && count > 0) list.selected = count - 1;
  ui_toast("Deleted.");
}

void files_screen(void)
{
  if (!ready) make_files();
  table();
  file_menu();
  rename_dialog();
  delete_dialog();
}
