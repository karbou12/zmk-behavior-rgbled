# ZMK RGB LED Behaviors

This module provides two ZMK behaviors that call the color indication APIs from
[`zmk-rgbled-widget`](https://github.com/karbou12/zmk-rgbled-widget/tree/feature/color-indication-api):

- `&rls`: set an RGB LED color for a duration.
- `&rlb`: blink an RGB LED color a specified number of times.
- A configurable wrapper behavior that forwards calls to another behavior and
  provides a configured solid-color or blink indication.

## Installation

Add this module to your `config/west.yml` and import its `west.yml` so west also
fetches the `zmk-rgbled-widget` dependency. Merge the following project entry
with your existing manifest (including its `karbou12` remote):

```yaml
manifest:
  remotes:
    - name: karbou12
      url-base: https://github.com/karbou12
  projects:
    - name: zmk-behavior-rgbled
      remote: karbou12
      revision: main
      import: west.yml
```

Enable the RGB LED widget in the keyboard configuration:

```conf
CONFIG_RGBLED_WIDGET_API=y
```

`CONFIG_ZMK_RGBLED_BEHAVIOR` is enabled by default when `RGBLED_WIDGET_API` is
enabled. It can be disabled explicitly if these behaviors are not needed.
The wrapper can be disabled with `CONFIG_ZMK_BEHAVIOR_RGBLED_WRAPPER=n`.

## Keymap usage

Include the color definitions in the keymap:

```c
#include <dt-bindings/zmk/rgbled.h>
```

Use the behavior bindings as follows:

```c
&rls LED_RED 750       /* Show red for 750 ms */
&rls LED_CYAN LED_KEEP /* Keep cyan on until another widget indication */
&rlb LED_GREEN 3       /* Blink green three times */
```

The behavior runs on key press; releasing the key does not cancel an indication.

### Wrapping another behavior

Declare a wrapper instance in the keymap's Devicetree. Its `target` is the
behavior to invoke, `color` and `type` configure its indication, and
`#binding-cells` must match the target behavior. The target's parameters are
forwarded unchanged. Set the cell count explicitly; it is not inferred from
the target.

```c
#include <dt-bindings/zmk/rgbled.h>

/ {
    behaviors {
        l_studio_unlock: l_studio_unlock {
            compatible = "zmk,behavior-rgbled-wrapper";
            #binding-cells = <0>;
            target = <&studio_unlock>;
            color = <LED_RED>;
            type = "blink";
            count = <3>;
            display-name = "RGB LED Studio Unlock";
        };

        led_mkp: led_mkp {
            compatible = "zmk,behavior-rgbled-wrapper";
            #binding-cells = <1>;
            target = <&mkp>;
            keycodes = <MB1>;
            color = <LED_CYAN>;
            type = "solid";
            duration-ms = <0>;
            display-name = "RGB LED mkp";
        };
    };
};
```

Use the wrapper instead of the original behavior in the keymap:

```c
/ {
    keymap {
        compatible = "zmk,keymap";
        layer_0 {
            &l_studio_unlock
            &led_mkp MB1 // Solid CYAN
            &led_mkp MB2 // No LED
        };
    };
};
```

Optionally, provide `keycodes` to limit the LED indication to matching keycodes.
When omitted or empty, every keycode is eligible. The wrapped behavior is still
forwarded for all keys; the allowlist only controls its LED indication. This
filter compares against the target binding's first parameter, so use it with a
target such as `&kp` whose first parameter is a keycode:

```c
#include <dt-bindings/zmk/keys.h>

keycodes = <A B C>;
```

For a blink indication, select `type = "blink"` and configure `count`:

```c
type = "blink";
count = <3>;
```

`duration-ms` defaults to 0 (forever) and is used by solid mode; `count`
defaults to 1 and is used by blink mode. The duration range is 0 to 5000 ms, and
the blink count range is 1–10. Solid mode sets the configured color on press
and restores the current layer color (or black when layer colors are disabled)
on release. Blink mode blinks on press and does not issue a color request on
release; the widget restores the current layer color when blinking finishes.
For a target that takes parameters, declare the wrapper with the same
`#binding-cells` count and pass those parameters in the keymap binding; they
are forwarded to the target.

### Colors

| Constant | Value | Color |
| --- | ---: | --- |
| `LED_BLACK` | 0 | Black (off) |
| `LED_RED` | 1 | Red |
| `LED_GREEN` | 2 | Green |
| `LED_YELLOW` | 3 | Yellow |
| `LED_BLUE` | 4 | Blue |
| `LED_MAGENTA` | 5 | Magenta |
| `LED_CYAN` | 6 | Cyan |
| `LED_WHITE` | 7 | White |

### Parameters

The `&rls` and `&rlb` behaviors take the color as their first parameter.

- `&rls color duration_ms`: duration must be from 0 to 5000 ms.
  `LED_KEEP` is 0 and keeps the selected color on until another widget
  indication is processed. A timed indication restores the current persistent
  layer color when it ends, or turns the LED off if layer colors are disabled.
- `&rlb color blink_count`: blink count must be from 1 to 10. Each blink uses
  `CONFIG_RGBLED_WIDGET_LAYER_BLINK_MS` for both the on and off intervals, then
  restores the current persistent layer color (or turns the LED off if layer
  colors are disabled).

Other widget indications, such as layer, connectivity, or battery indications,
can replace a color set with `LED_KEEP`.

When `CONFIG_ZMK_BEHAVIOR_METADATA` is enabled, the behaviors also provide
parameter metadata for tools that consume ZMK behavior metadata.
