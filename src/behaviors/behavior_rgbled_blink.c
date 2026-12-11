/*
 * Copyright (c) 2026 Tano Karbou (github: karbou12 / X: @karbou_12)
 *
 * SPDX-License-Identifier: MIT
 */

#define DT_DRV_COMPAT zmk_behavior_rgbled_blink

#include <zephyr/device.h>
#include <zephyr/logging/log.h>
#include <drivers/behavior.h>

#include <zmk/behavior.h>
#include <zmk_rgbled_widget/widget.h>
#include <dt-bindings/zmk/rgbled.h>

#define MAX_BLINK_COUNT 10
#define MIN_BLINK_COUNT 1

LOG_MODULE_DECLARE(behavior_rgbled, CONFIG_BEHAVIOR_RGBLED_LOG_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
static const struct behavior_parameter_value_metadata blink_rgbled_param1_values[] = {
    {
        .display_name = "Black",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE,
        .value = LED_BLACK,
    },
    {
        .display_name = "Red",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE,
        .value = LED_RED,
    },
    {
        .display_name = "Green",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE,
        .value = LED_GREEN,
    },
    {
        .display_name = "Yellow",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE,
        .value = LED_YELLOW,
    },
    {
        .display_name = "Blue",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE,
        .value = LED_BLUE,
    },
    {
        .display_name = "Magenta",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE,
        .value = LED_MAGENTA,
    },
    {
        .display_name = "Cyan",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE,
        .value = LED_CYAN,
    },
    {
        .display_name = "White",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE,
        .value = LED_WHITE,
    },
};

static const struct behavior_parameter_value_metadata blink_rgbled_param2_values[] = {
    {
        .display_name = "Blink Count",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_RANGE,
        .range = {.min = MIN_BLINK_COUNT, .max = MAX_BLINK_COUNT},
    },
};

static const struct behavior_parameter_metadata_set blink_rgbled_metadata_set = {
    .param1_values = blink_rgbled_param1_values,
    .param1_values_len = ARRAY_SIZE(blink_rgbled_param1_values),
    .param2_values = blink_rgbled_param2_values,
    .param2_values_len = ARRAY_SIZE(blink_rgbled_param2_values),
};

static const struct behavior_parameter_metadata_set metadata_sets[] = {blink_rgbled_metadata_set};

static const struct behavior_parameter_metadata metadata = {
    .sets_len = ARRAY_SIZE(metadata_sets),
    .sets = metadata_sets,
};
#endif // IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)

static int on_blink_rgbled_binding_pressed(struct zmk_behavior_binding *binding,
                                           struct zmk_behavior_binding_event event) {
    ARG_UNUSED(event);

    if (binding->param1 > LED_WHITE) {
        LOG_ERR("Invalid color parameter: %d", binding->param1);
        return ZMK_BEHAVIOR_OPAQUE;
    }
    if (binding->param2 < MIN_BLINK_COUNT || MAX_BLINK_COUNT < binding->param2) {
        LOG_ERR("Invalid blink count parameter: %d", binding->param2);
        return ZMK_BEHAVIOR_OPAQUE;
    }
    if (zmk_rgbled_widget_blink_color(binding->param1, binding->param2) != 0) {
        LOG_ERR("Failed to queue blink request for color %d with count %d", binding->param1, binding->param2);
        return ZMK_BEHAVIOR_OPAQUE;
    }
    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_blink_rgbled_binding_released(struct zmk_behavior_binding *binding,
                                            struct zmk_behavior_binding_event event) {
    ARG_UNUSED(binding);
    ARG_UNUSED(event);

    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api blink_rgbled_driver_api = {
    .binding_pressed = on_blink_rgbled_binding_pressed,
    .binding_released = on_blink_rgbled_binding_released,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .parameter_metadata = &metadata,
#endif // IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
};

#define BLINK_RGBLED_INST(n)                                             \
    BEHAVIOR_DT_INST_DEFINE(n,                                                  \
                            NULL,                                               \
                            NULL,                                               \
                            NULL,                                               \
                            NULL,                                               \
                            POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT,   \
                            &blink_rgbled_driver_api);

DT_INST_FOREACH_STATUS_OKAY(BLINK_RGBLED_INST)
#endif
