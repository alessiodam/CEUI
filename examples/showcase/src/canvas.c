#include "screens.h"
#include "theme.h"

#define PLOT_HEIGHT 96
#define WAVE_STEPS 32
#define QUADRANTS 4
#define QUARTER (WAVE_STEPS / QUADRANTS)
#define AMPLITUDE 100
#define SAMPLES 48
#define FRAME_MS 40
#define SCENE_WIDTH 256
#define SCENE_HEIGHT 128
#define BALL_RADIUS 4
#define BALL_STEP 5
#define SPEED_MIN 1
#define SPEED_MAX 4
#define SPEED_STEP 1
#define SPRITE_SIZE 16
#define SPRITE_SCALE 2
#define CHECKER 4

typedef struct {
  bool running, badge_ready;
  int speed, phase, ball_x, ball_y, step_x, step_y;
  unsigned long tick;
  unsigned version;
} scene_t;

static const uint8_t quarter_wave[QUARTER + 1] = {0, 20, 38, 56, 71, 83, 92, 98, 100};
static const int badge_and_text[] = {UI_AUTO, UI_FILL};

gfx_UninitedSprite(badge, SPRITE_SIZE, SPRITE_SIZE);

static scene_t scene = {.running = true, .speed = SPEED_MIN, .step_x = BALL_STEP, .step_y = BALL_STEP};

static int wave(int step)
{
  int quadrant = step / QUARTER % QUADRANTS, offset = step % QUARTER;
  int value = quarter_wave[quadrant % 2 ? QUARTER - offset : offset];
  return quadrant >= QUADRANTS / 2 ? -value : value;
}

static void bounce(int *position, int *step, int limit)
{
  *position += *step;
  if (*position <= 0 || *position >= limit) *step = -*step;
  if (*position < 0) *position = 0;
  if (*position > limit) *position = limit;
}

static void draw_scene(ui_rect_t area, void *context)
{
  const scene_t *s = context;
  int middle = area.y + area.h / 2, reach = area.h / 2 - 1;
  int last_x = area.x, last_y = middle - wave(s->phase) * reach / AMPLITUDE;

  gfx_SetColor(ui_color(UI_LINE));
  gfx_HorizLine(area.x, middle, area.w);
  gfx_SetColor(ui_color(UI_ACCENT));
  for (int i = 1; i <= SAMPLES; i++) {
    int x = area.x + i * (area.w - 1) / SAMPLES;
    int y = middle - wave(s->phase + i) * reach / AMPLITUDE;
    gfx_Line_NoClip((uint24_t)last_x, (uint8_t)last_y, (uint24_t)x, (uint8_t)y);
    last_x = x;
    last_y = y;
  }
  gfx_SetColor(ui_color(SLOT_GOLD));
  gfx_FillCircle(area.x + BALL_RADIUS + s->ball_x * (area.w - 2 * BALL_RADIUS) / SCENE_WIDTH,
                 area.y + BALL_RADIUS + s->ball_y * (area.h - 2 * BALL_RADIUS) / SCENE_HEIGHT, BALL_RADIUS);
}

static void make_badge(void)
{
  badge->width = SPRITE_SIZE;
  badge->height = SPRITE_SIZE;
  for (int y = 0; y < SPRITE_SIZE; y++)
    for (int x = 0; x < SPRITE_SIZE; x++)
      badge->data[y * SPRITE_SIZE + x] = ui_color((x / CHECKER + y / CHECKER) % 2 ? UI_ACCENT : SLOT_GOLD);
  scene.badge_ready = true;
}

static void animate(void)
{
  unsigned long now = ui_ms();

  if (!scene.running) return;
  ui_wake(FRAME_MS);
  if (now - scene.tick < FRAME_MS) return;
  scene.tick = now;
  scene.phase = (scene.phase + scene.speed) % WAVE_STEPS;
  for (int i = 0; i < scene.speed; i++) {
    bounce(&scene.ball_x, &scene.step_x, SCENE_WIDTH);
    bounce(&scene.ball_y, &scene.step_y, SCENE_HEIGHT);
  }
  scene.version++;
}

void canvas_screen(void)
{
  if (!scene.badge_ready) make_badge();
  ui_toggle("Animate", &scene.running);
  ui_slider("Speed", &scene.speed, SPEED_MIN, SPEED_MAX, SPEED_STEP);
  ui_canvas(PLOT_HEIGHT, draw_scene, &scene, scene.version);
  ui_columns(ARRAY_LEN(badge_and_text), badge_and_text);
  ui_image(badge, SPRITE_SCALE);
  ui_text("This sprite is drawn with palette slots, so it follows dark mode and the accent color.");
  ui_columns(1, NULL);
  animate();
}
