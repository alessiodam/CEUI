# Keys and focus

CEUI is driven by the keypad. One widget at a time has focus, the arrow keys move it, and `[enter]` activates it.

## The keys

| Key | Meaning |
| --- | --- |
| Arrows | Move focus, unless the focused widget uses that arrow |
| `[enter]`, `[2nd]` | Activate the focused widget |
| `[clear]` | Close the top modal or menu. In a text field it clears the text first. Otherwise it is left for your program, usually as "back" |
| `[y=]` `[window]` `[zoom]` `[trace]` `[graph]` | The five softkeys, `UI_F1` to `UI_F5` |
| `[alpha]` | Cycle a text field's mode |
| `[del]` | Delete in text fields and numbers |
| `[left]`, `[right]` | Page up and down in a list, or in a scroll area that has no focusable widget |

Arrows and `[del]` repeat while held: the first repeat comes after `UI_REPEAT_DELAY_MS` (400 ms), then one every
`UI_REPEAT_MS` (60 ms). Every frame handles one key event. Presses that arrive during a long frame are queued, up to
4.

## Which widgets use which arrows

An arrow that the focused widget does not use moves focus. Each widget declares the arrows it uses:

| Widget | Arrows it keeps |
| --- | --- |
| Slider, choice, number, tabs, text field | Left and right |
| List | Left and right for paging, up or down while the selection can still move that way |
| Text area | Left and right, up or down while the caret can still move between lines |
| Scroll area with no focusable widget | Left and right for paging |
| Everything else | None |

So in a list, `[down]` moves the selection until the last row, and the next `[down]` leaves the list.

## Spatial navigation

Focus moves by position on the screen, not by the order of your calls. When an arrow moves focus, CEUI looks at the
focusable widgets on the top layer whose near edge lies beyond the middle of the focused widget in that direction. It
picks the one with the smallest distance along the arrow plus twice the gap across it, then the closest center. This
one rule handles stacks, rows of buttons, grids and forms with labels of mixed widths.

Focus moves using the widget positions of the frame before, before the new frame is built, so a focus move costs one
frame.

In a scroll area:

- when no widget lies in that direction but the area can still scroll that way, it scrolls by one row instead, and a
  widget that comes into view takes focus once it is reached;
- when focus moves to a widget that is partly hidden, the area scrolls so it is fully visible;
- an area with no focusable widget inside becomes a focus stop of its own, so the user can scroll long text.

At startup, and whenever a modal or menu opens, focus goes to the first focusable widget on the top layer. When a
layer closes, focus goes back to the widget that had it below.

## Choosing the focus yourself

`ui_focus_here()` gives focus to the next widget. Use it once, for example to start a form on its first field:

```c
if (form.focus_name) {
  ui_focus_here();
  form.focus_name = false;
}
ui_input("Name", form.name, sizeof form.name, UI_INPUT_UPPER);
```

If you call `ui_focus_here()` in the frame a layer closes, it wins over the restored focus.

`ui_focused()` says whether the widget just placed has focus. Use it for help text that follows the focus:

```c
ui_input("Password", form.password, sizeof form.password, UI_INPUT_SECRET);
if (ui_focused()) ui_caption("At least 4 characters.");
```

## Ids

Each focusable widget has an id, so CEUI can find the focused widget again in the next frame. The id is:

- the address of the widget's state variable when it has one (`&sound`; for a radio button, the address plus the
  option);
- otherwise a hash of its label, for buttons;

mixed with the id of the container it is in. Ids stay the same when widgets above appear or disappear, so focus does
not jump.

Two cases need help. A button whose label changes would get a new id each time and lose focus, and two buttons with
the same label in one container would share an id. `ui_next_id(n)` sets the id of the next widget instead:

```c
ui_next_id(DOWNLOAD_ID);
if (ui_button(downloading ? "Pause" : "Download")) downloading = !downloading;
```

The number only has to be unique among the widgets in the same container.

## Disabling widgets

`ui_enabled(false)` draws every following widget in its disabled colors and makes it ignore keys, until
`ui_enabled(true)`. Disabled widgets cannot take focus, so the arrows skip them. Every frame starts enabled.

```c
ui_check("Lock the choices", &locked);
ui_enabled(!locked);
ui_choice("Mode", &mode, modes, 3);
ui_enabled(true);
```

```{figure} ../_static/screens/controls_locked.png
:figclass: screen
:alt: Disabled choice, radio and select widgets

The lock check box disables the choices below it.
```

## Reading keys yourself

`ui_key()` returns the key event of this frame if no widget used it, or 0. `ui_key_pressed(key)` returns true and
uses the key up when it matches, so no other code sees it afterwards. Key codes are the ones of `os_GetCSC`
(`sk_Up`, `sk_Enter`, `sk_Clear`, `sk_Graph`, from `<ti/getcsc.h>`, which `ui.h` includes).

Check your shortcuts after the widgets:

```c
while (ui_frame()) {
  ui_titlebar(screen->title, NULL);
  screen->show();
  if (ui_key_pressed(sk_Clear)) screen = &home;
}
```

A widget that used the key has already set it to 0, so `[clear]` in a text field empties the field first, and only
`[clear]` on an empty field reaches your code.

## Keys during long work

Presses are read while CEUI waits, every fourth widget and before every rectangle it draws. A press that starts and
ends while your own code runs for a long time between widgets is missed. Call `ui_listen()` from that code now and
then to catch it. See [long work between widgets](frame-loop.md#long-work-between-widgets).
