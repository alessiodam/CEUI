# API reference

The whole API is two headers. `ui.h` has every function and is the only one a program includes; it includes
`ui_theme.h`, which has the style types, palette roles and theme objects.

::::{grid} 1 2 2 3
:gutter: 3

:::{grid-item-card} Frame loop and time
:link: frame
:link-type: doc
`ui_init`, `ui_frame`, `ui_quit`, `ui_exit`, `ui_wake`, `ui_ms`.
:::

:::{grid-item-card} Keys and focus
:link: input
:link-type: doc
Reading keys, ids, enabling and focus.
:::

:::{grid-item-card} Layout
:link: layout
:link-type: doc
Columns, heights, panels and scroll areas.
:::

:::{grid-item-card} Widgets
:link: widgets
:link-type: doc
Title bar, softkeys, text, buttons, values and text input.
:::

:::{grid-item-card} Lists, tables and tabs
:link: lists
:link-type: doc
Virtual lists, table headers and tabs.
:::

:::{grid-item-card} Overlays
:link: overlays
:link-type: doc
Modals, messages, confirmations, menus and toasts.
:::

:::{grid-item-card} Drawing
:link: drawing
:link-type: doc
Images and canvases.
:::

:::{grid-item-card} Styles and colors
:link: styling
:link-type: doc
Per-widget styles and the palette at run time.
:::

:::{grid-item-card} Theme header
:link: theme
:link-type: doc
Style types, roles, macros and theme objects.
:::
::::

## Every function

| Function | Returns |
| --- | --- |
| [`ui_init`](frame.md#ui_init), [`ui_exit`](frame.md#ui_exit), [`ui_quit`](frame.md#ui_quit), [`ui_invalidate`](frame.md#ui_invalidate), [`ui_wake`](frame.md#ui_wake) | Nothing |
| [`ui_frame`](frame.md#ui_frame) | False once `ui_quit` was called |
| [`ui_ms`](frame.md#ui_ms) | Milliseconds since `ui_init` |
| [`ui_key`](input.md#ui_key) | This frame's unused key, or 0 |
| [`ui_key_pressed`](input.md#ui_key_pressed) | True when the key matched; it is used up |
| [`ui_listen`](input.md#ui_listen), [`ui_next_id`](input.md#ui_next_id), [`ui_enabled`](input.md#ui_enabled), [`ui_focus_here`](input.md#ui_focus_here) | Nothing |
| [`ui_focused`](input.md#ui_focused) | True when the last widget has focus |
| [`ui_next_style`](styling.md#ui_next_style), [`ui_palette`](styling.md#ui_palette), [`ui_set_color`](styling.md#ui_set_color) | Nothing |
| [`ui_color`](styling.md#ui_color) | The palette index of a slot |
| [`ui_fmt`](widgets.md#ui_fmt) | The formatted text |
| [`ui_columns`](layout.md#ui_columns), [`ui_height`](layout.md#ui_height), [`ui_space`](layout.md#ui_space), [`ui_separator`](layout.md#ui_separator) | Nothing |
| [`ui_panel_begin`](layout.md#ui_panel_begin), [`ui_panel_end`](layout.md#ui_panel_end), [`ui_scroll_begin`](layout.md#ui_scroll_begin), [`ui_scroll_end`](layout.md#ui_scroll_end) | Nothing |
| [`ui_titlebar`](widgets.md#ui_titlebar) | Nothing |
| [`ui_softkeys`](widgets.md#ui_softkeys) | `UI_F1` to `UI_F5`, or -1 |
| [`ui_heading`](widgets.md#ui_heading), [`ui_text`](widgets.md#ui_text), [`ui_caption`](widgets.md#ui_caption), [`ui_label`](widgets.md#ui_label) | Nothing |
| [`ui_button`](widgets.md#ui_button), [`ui_icon_button`](widgets.md#ui_icon_button) | True in the frame it is activated |
| [`ui_check`](widgets.md#ui_check), [`ui_toggle`](widgets.md#ui_toggle), [`ui_choice`](widgets.md#ui_choice), [`ui_select`](widgets.md#ui_select), [`ui_slider`](widgets.md#ui_slider), [`ui_number`](widgets.md#ui_number) | True in the frame the value changed |
| [`ui_radio`](widgets.md#ui_radio) | True in the frame it is activated |
| [`ui_progress`](widgets.md#ui_progress), [`ui_spinner`](widgets.md#ui_spinner) | Nothing |
| [`ui_input`](widgets.md#ui_input) | True when `[enter]` is pressed |
| [`ui_textarea`](widgets.md#ui_textarea) | True in the frame the text changed |
| [`ui_list_begin`](lists.md#ui_list_begin) | Nothing |
| [`ui_list_next`](lists.md#ui_list_next) | True for each visible row |
| [`ui_list_end`](lists.md#ui_list_end) | The activated row, or -1 |
| [`ui_header`](lists.md#ui_header) | Nothing |
| [`ui_tabs`](lists.md#ui_tabs) | True in the frame the tab changed |
| [`ui_modal_begin`](overlays.md#ui_modal_begin) | True while the modal is open |
| [`ui_modal_end`](overlays.md#ui_modal_end), [`ui_message`](overlays.md#ui_message), [`ui_toast`](overlays.md#ui_toast) | Nothing |
| [`ui_confirm`](overlays.md#ui_confirm) | `UI_YES`, `UI_NO` or `UI_PENDING` |
| [`ui_menu`](overlays.md#ui_menu) | The picked item, or -1 |
| [`ui_image`](drawing.md#ui_image), [`ui_canvas`](drawing.md#ui_canvas) | Nothing |

```{toctree}
:hidden:

frame
input
layout
widgets
lists
overlays
drawing
styling
theme
```
