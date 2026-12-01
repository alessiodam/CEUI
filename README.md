# CEUI
CEUI is an immediate-mode UI toolkit for TI-84 Plus CE C programs and flash apps. It is compiled into your program, so you only pay for the widgets you use. It needs only `graphx` on the calculator.

```c
#include <ui.h>

int main(void)
{
  int presses = 0;

  ui_init();
  while (ui_frame()) {
    ui_titlebar("Hello", NULL);
    if (ui_button("Press me")) presses++;
    ui_label(ui_fmt("Pressed %d times", presses));
    if (ui_key_pressed(sk_Clear)) ui_quit();
  }
  ui_exit();
  return 0;
}
```

## Setup
Add CEUI as a submodule under `vendor/`:

```sh
git submodule add https://github.com/alessiodam/CEUI vendor/ceui
git -C vendor/ceui checkout "$(git -C vendor/ceui describe --tags --abbrev=0 origin/main)"
```

This pins the newest [release](https://github.com/alessiodam/CEUI/releases). Run the same `checkout` after
`git -C vendor/ceui fetch --tags` to update.

Then include it in your makefile, before the toolchain:

```make
UI_THEME = default
include vendor/ceui/ui.mk
include $(shell cedev-config --makefile)
```

Themes: `default`, `dark`, `classic`, `contrast`, or `none` to use your own (see `examples/showcase/src/theme.c`).

## Examples
- `examples/hello`: the smallest program.
- `examples/showcase`: every widget, a custom theme, dark mode.

## Docs
The guide and API reference are at https://ceui-docs.alessiodam.dev/, built from `docs/`.

## Tests
```sh
make -C tests/host
make -C tests/cebox && cebox test tests/cebox
```

## License
zlib (see [LICENSE](LICENSE))
