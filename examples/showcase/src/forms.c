#include <string.h>
#include "screens.h"
#include "theme.h"

#define NAME_SIZE 17
#define PASSWORD_SIZE 17
#define CITY_SIZE 25
#define NOTES_SIZE 400
#define NOTES_HEIGHT 72
#define PASSWORD_MIN 4
#define AGE_MIN 5
#define AGE_MAX 120
#define AGE_START 16

static const char *const roles[] = {"Student", "Teacher", "Parent", "Other"};

static struct {
  char name[NAME_SIZE], password[PASSWORD_SIZE], city[CITY_SIZE], notes[NOTES_SIZE];
  int age;
  uint8_t role;
  bool newsletter, focus_name, problem_open, confirm_open;
  const char *problem;
  ui_scroll_t scroll, notes_scroll;
} form = {.age = AGE_START, .focus_name = true};

static void clear_form(void)
{
  form.name[0] = form.password[0] = form.city[0] = form.notes[0] = '\0';
  form.age = AGE_START;
  form.role = 0;
  form.newsletter = false;
  form.focus_name = true;
}

static const char *find_problem(void)
{
  if (!form.name[0]) return "Type your name first.";
  if (strlen(form.password) < PASSWORD_MIN) return "The password needs at least 4 characters.";
  return NULL;
}

static void fields(void)
{
  ui_heading("Create an account");
  if (form.focus_name) {
    ui_focus_here();
    form.focus_name = false;
  }
  ui_input("Name", form.name, sizeof form.name, UI_INPUT_UPPER);
  ui_input("Password", form.password, sizeof form.password, UI_INPUT_SECRET);
  if (ui_focused()) ui_caption("At least 4 characters. Press alpha to switch between letters and numbers.");
  ui_input("City", form.city, sizeof form.city, 0);
  ui_number("Age", &form.age, AGE_MIN, AGE_MAX);
  ui_select("Role", &form.role, roles, ARRAY_LEN(roles));
  ui_check("Send me news", &form.newsletter);
}

static void notes(void)
{
  ui_heading("Notes");
  ui_textarea(form.notes, sizeof form.notes, &form.notes_scroll, NOTES_HEIGHT);
  ui_caption(ui_fmt("%u of %u characters", (unsigned)strlen(form.notes), (unsigned)(NOTES_SIZE - 1)));
}

static void actions(void)
{
  ui_columns(2, NULL);
  if (ui_button("Clear")) clear_form();
  ui_next_style(&style_primary);
  if (ui_button("Create")) {
    form.problem = find_problem();
    form.problem_open = form.problem != NULL;
    form.confirm_open = form.problem == NULL;
  }
  ui_columns(1, NULL);
}

void forms_screen(void)
{
  ui_scroll_begin(&form.scroll, UI_FILL);
  fields();
  notes();
  actions();
  ui_scroll_end();

  ui_message(&form.problem_open, "Check the form", form.problem);
  int answer = ui_confirm(&form.confirm_open, "Create account",
                          ui_fmt("Create an account for %s, age %d?", form.name, form.age), "Create");
  if (answer == UI_YES) {
    ui_toast(ui_fmt("Welcome, %s.", form.name));
    clear_form();
  }
}
