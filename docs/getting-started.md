# Getting started

This page takes you from nothing to a CEUI program running on a calculator or in an emulator.

## Requirements

| What | Version |
| --- | --- |
| [CE C toolchain](https://github.com/CE-Programming/toolchain/releases) | v15.0 or newer |
| [CE libraries](https://github.com/CE-Programming/libraries/releases) | Any recent release, on the calculator |
| git | Any version with submodules |
| Calculator | TI-84 Plus CE or TI-83 Premium CE, or an emulator such as CEmu |

CEUI has no other dependencies. It uses `graphx` for drawing and reads the keypad registers directly, so the only
CE libraries it needs on the calculator are `graphx` and `libload`.

## Install the toolchain

Download the newest stable release of the CE C toolchain for your system from its
[releases page](https://github.com/CE-Programming/toolchain/releases) and follow its install notes. Once its `bin`
folder is on your `PATH`, this prints the version:

```sh
cedev-config --version
```

## Add CEUI to your project

CEUI is not a library you install. Its sources are compiled into each program, so you keep a copy in your project as
a git submodule under `vendor/ceui`:

```sh
git submodule add https://github.com/alessiodam/CEUI vendor/ceui
```

CEUI is released in numbered versions, listed on the [releases page](https://github.com/alessiodam/CEUI/releases).
Pin the submodule to the newest one instead of whatever `main` holds today:

```sh
git -C vendor/ceui checkout "$(git -C vendor/ceui describe --tags --abbrev=0 origin/main)"
git add vendor/ceui
```

When someone clones your project later, they fetch it with `git submodule update --init`.

### Updating CEUI

Fetch the new tags, check out the version you want and commit the submodule:

```sh
git -C vendor/ceui fetch --tags
git -C vendor/ceui checkout "$(git -C vendor/ceui describe --tags --abbrev=0 origin/main)"
git add vendor/ceui
git commit -m "Update CEUI"
```

Versions follow `MAJOR.MINOR.PATCH`. While CEUI is at `0.x`, a new minor version can change the API; its release
notes say what changed and how to update your code. A new patch version only fixes bugs.

## The makefile

Include `ui.mk` before the toolchain's makefile. `ui.mk` adds CEUI's sources and the theme you pick to the build, and
its include folders to `CFLAGS`.

```make
NAME = HELLO
DESCRIPTION = "My first CEUI program"
COMPRESSED = NO

CFLAGS = -Wall -Wextra -Oz
EXTRA_LDFLAGS += --no-warn-execstack
EXTRA_PRE_LDFLAGS += --no-warn-execstack

UI_THEME = default
include vendor/ceui/ui.mk
include $(shell cedev-config --makefile)
```

| Variable | Meaning |
| --- | --- |
| `UI_THEME` | `default`, `dark`, `classic`, `contrast`, or `none` when your program brings its own theme. See [themes](guide/themes.md) |
| `CFLAGS` | Set it before `ui.mk`. Configuration macros like `-DUI_COMMANDS=4096` go here, see [configuration](guide/configuration.md) |
| `EXTRA_LDFLAGS`, `EXTRA_PRE_LDFLAGS` | The two `--no-warn-execstack` lines silence a linker warning about executable stacks. They are optional; the CEUI examples use them so the build has no warnings |

If `CFLAGS` is not set, `ui.mk` uses `-Wall -Wextra -Oz`.

## The hello program

Put this in `src/main.c`:

```c
#include <ui.h>

static const char *const keys[UI_SOFTKEYS] = {NULL, NULL, NULL, NULL, "Quit"};

int main(void)
{
  int presses = 0;

  ui_init();
  while (ui_frame()) {
    if (ui_softkeys(keys) == UI_F5) ui_quit();
    ui_titlebar("Hello", NULL);
    ui_text("Press enter on the button below.");
    if (ui_button("Press me")) presses++;
    ui_label(ui_fmt("Pressed %d times", presses));
  }
  ui_exit();
  return 0;
}
```

`ui_init` switches the screen to graphx and the keypad to CEUI. Each pass through the `while` loop is one frame:
`ui_frame` waits until a key is pressed, then you describe the whole screen again. `ui_button` returns true in the
frame the button is pressed, so `presses` is just an `int` in `main`. `[graph]` is the fifth softkey, `UI_F5`, and
`ui_quit` makes the next `ui_frame` return false. `ui_exit` gives the screen and keypad back to the OS.

The [frame loop](guide/frame-loop.md) page explains this model in detail.

## Build it

```sh
make
```

The program ends up in `bin/HELLO.8xp`. The build should print no warnings. A program that uses only this much of
CEUI is about 17 KB.

## Send it to a calculator or emulator

| File | Where it comes from |
| --- | --- |
| `bin/HELLO.8xp` | Your build |
| `clibs.8xg` | The [CE libraries release](https://github.com/CE-Programming/libraries/releases). It holds every CE library; CEUI needs only `LibLoad` and `graphx` from it |

Most calculators already have the CE libraries. If yours does not, or they are older than your toolchain, send
`clibs.8xg` once. Use TI Connect CE or [tilp](https://github.com/debrouxl/tilp_and_gfm) for a real calculator, or
drag the files onto CEmu.

## Run it

On the home screen, press `[prgm]`, pick `HELLO` and press `[enter]` to run the line it pastes. OS 5.5 and later do
not run native programs by themselves; on those, start it through [arTIfiCE](https://yvantt.github.io/arTIfiCE/) or a
shell such as [Cesium](https://github.com/mateoconlechuga/cesium). CEmu runs it the same way.

```{figure} _static/screens/hello_start.png
:figclass: screen
:alt: The hello program after it starts

The hello program right after it starts. The button has focus.
```

```{figure} _static/screens/hello_three_presses.png
:figclass: screen
:alt: The hello program after three presses of enter

After pressing `[enter]` three times.
```

Press `[graph]` to quit.

## Next steps

::::{grid} 1 2 2 2
:gutter: 2

:::{grid-item-card} The frame loop
:link: guide/frame-loop
:link-type: doc
How immediate mode works and where your state lives.
:::

:::{grid-item-card} Widgets
:link: guide/widgets
:link-type: doc
Every widget with an example and a screenshot.
:::

:::{grid-item-card} Themes
:link: guide/themes
:link-type: doc
Pick a built-in theme or write your own.
:::

:::{grid-item-card} The showcase
:link: https://github.com/alessiodam/CEUI/tree/main/examples/showcase
A program with seven screens that uses every widget, a custom theme and dark mode.
:::
::::
