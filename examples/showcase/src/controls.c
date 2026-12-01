#include "screens.h"
#include "theme.h"

#define VOLUME_MAX 10
#define VOLUME_STEP 1
#define SPEED_MIN 1
#define SPEED_MAX 500
#define DOWNLOAD_ID 1
#define DOWNLOAD_BYTES 48000UL
#define DOWNLOAD_BYTES_PER_SECOND 6000UL
#define MS_PER_SECOND 1000UL
#define DOWNLOAD_FRAME_MS 50

static const char *const modes[] = {"Normal", "Sci", "Eng"};
static const char *const angles[] = {"Radian", "Degree"};
static const char *const sizes[] = {"Small", "Medium", "Large"};
static const int button_and_bar[] = {UI_AUTO, UI_FILL};

static struct {
  bool sound, wifi, locked, downloading;
  uint8_t mode, angle, size;
  int volume, speed, presses;
  unsigned long downloaded, tick;
  ui_scroll_t scroll;
} controls = {.sound = true, .volume = VOLUME_MAX / 2, .speed = SPEED_MIN};

static void buttons(void)
{
  ui_heading("Buttons");
  ui_columns(3, NULL);
  if (ui_button("Plain")) controls.presses++;
  ui_next_style(&style_primary);
  if (ui_button("Primary")) controls.presses++;
  ui_next_style(&style_danger);
  if (ui_button("Reset")) controls.presses = 0;
  ui_columns(1, NULL);
  ui_caption(ui_fmt("Pressed %d times", controls.presses));
}

static void switches(void)
{
  ui_heading("Switches");
  ui_toggle("Sound", &controls.sound);
  ui_toggle("Wi-Fi", &controls.wifi);
  ui_check("Lock the choices", &controls.locked);
}

static void choices(void)
{
  ui_heading("Choices");
  ui_enabled(!controls.locked);
  ui_choice("Mode", &controls.mode, modes, ARRAY_LEN(modes));
  ui_columns(ARRAY_LEN(angles), NULL);
  for (uint8_t i = 0; i < ARRAY_LEN(angles); i++) ui_radio(angles[i], &controls.angle, i);
  ui_columns(1, NULL);
  ui_select("Text size", &controls.size, sizes, ARRAY_LEN(sizes));
  ui_enabled(true);
}

static void values(void)
{
  ui_heading("Values");
  ui_slider("Volume", &controls.volume, 0, VOLUME_MAX, VOLUME_STEP);
  ui_number("Speed", &controls.speed, SPEED_MIN, SPEED_MAX);
  ui_caption(ui_fmt("Volume %d, speed %d", controls.volume, controls.speed));
}

static void download_step(void)
{
  unsigned long now = ui_ms();

  controls.downloaded += (now - controls.tick) * DOWNLOAD_BYTES_PER_SECOND / MS_PER_SECOND;
  controls.tick = now;
  if (controls.downloaded < DOWNLOAD_BYTES) {
    ui_wake(DOWNLOAD_FRAME_MS);
    return;
  }
  controls.downloaded = DOWNLOAD_BYTES;
  controls.downloading = false;
  ui_toast("The download finished.");
}

static void progress(void)
{
  ui_heading("Progress");
  ui_columns(ARRAY_LEN(button_and_bar), button_and_bar);
  ui_next_id(DOWNLOAD_ID);
  if (ui_button(controls.downloading ? "Pause" : "Download")) {
    controls.downloading = !controls.downloading;
    controls.tick = ui_ms();
    if (controls.downloaded == DOWNLOAD_BYTES) controls.downloaded = 0;
  }
  ui_progress(controls.downloaded, DOWNLOAD_BYTES);
  ui_columns(1, NULL);
  if (controls.downloading) {
    ui_spinner();
    download_step();
  }
  ui_caption(ui_fmt("%lu of %lu bytes", controls.downloaded, DOWNLOAD_BYTES));
}

void controls_screen(void)
{
  ui_scroll_begin(&controls.scroll, UI_FILL);
  buttons();
  switches();
  choices();
  values();
  progress();
  ui_scroll_end();
}
