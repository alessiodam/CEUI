---
og:description: An immediate-mode UI toolkit for TI-84 Plus CE C programs and flash apps.
---

# CEUI

CEUI is an immediate-mode UI toolkit for TI-84 Plus CE C programs and flash apps. It is compiled into your program,
so you only pay for the widgets you use, and it needs only `graphx` on the calculator.

<video class="tour" controls muted loop playsinline src="_static/videos/tour.mp4"></video>

[Get started](getting-started.md) · [Guide](guide/index.md) · [API reference](api/index.md) · [GitHub](https://github.com/alessiodam/CEUI)

::::{grid} 1 2 2 3
:gutter: 3

:::{grid-item-card} {octicon}`sync;1.1em;sd-text-primary` Immediate mode
:link: guide/frame-loop
:link-type: doc
Call widgets from a loop. State lives in your own variables, with no widget tree and no callbacks.
:::

:::{grid-item-card} {octicon}`package;1.1em;sd-text-primary` Pay for what you use
:link: guide/performance
:link-type: doc
Link time optimization drops every widget, style and glyph your program never calls.
:::

:::{grid-item-card} {octicon}`move-to-end;1.1em;sd-text-primary` Keypad first
:link: guide/keys-and-focus
:link-type: doc
Arrows move focus spatially across rows, grids and forms. Scroll areas follow the focus.
:::

:::{grid-item-card} {octicon}`apps;1.1em;sd-text-primary` Every common widget
:link: guide/widgets
:link-type: doc
Buttons, switches, sliders, pickers, text fields, lists, tables, tabs, dialogs, menus and toasts.
:::

:::{grid-item-card} {octicon}`paintbrush;1.1em;sd-text-primary` Themes as data
:link: guide/themes
:link-type: doc
Four built-in themes. A style is a 29 byte record and colors are palette slots, so dark mode is a palette write.
:::

:::{grid-item-card} {octicon}`zap;1.1em;sd-text-primary` Redraws only what changed
:link: guide/performance
:link-type: doc
Each frame is compared with the one before, and only the tiles under changed commands are drawn again.
:::
::::

## At a glance

::::{tab-set}
:::{tab-item} Program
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
:::
:::{tab-item} Makefile
```make
NAME = HELLO
UI_THEME = default
include vendor/ceui/ui.mk
include $(shell cedev-config --makefile)
```
:::
::::

```{figure} _static/screens/gallery_default_top.png
:figclass: screen
:alt: The CEUI gallery test program in the default theme

The gallery test program in the default theme.
```

```{toctree}
:hidden:
:caption: Start

getting-started
```

```{toctree}
:hidden:
:caption: Guide

guide/index
```

```{toctree}
:hidden:
:caption: Reference

api/index
```
