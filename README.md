# ZMK RGB LED Behaviors

This module provides two ZMK behaviors that call the color indication APIs from
[`zmk-rgbled-widget`](https://github.com/karbou12/zmk-rgbled-widget/tree/feature/color-indication-api):

- `&rls`: set an RGB LED color for a duration.
- `&rlb`: blink an RGB LED color a specified number of times.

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

Both behaviors take the color as their first parameter.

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
