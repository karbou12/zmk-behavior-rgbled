/*
 * Copyright (c) 2026 Tano Karbou (github: karbou12 / X: @karbou_12)
 *
 * SPDX-License-Identifier: MIT
 */

#define DT_DRV_COMPAT zmk_behavior_rgbled_solid

#include <zephyr/device.h>
#include <zephyr/logging/log.h>
#include <drivers/behavior.h>

#include <zmk/behavior.h>
#include <zmk_rgbled_widget/widget.h>
#include <dt-bindings/zmk/rgbled.h>

#define MIN_DURATION_MSEC 0
#define MAX_DURATION_MSEC 5000

LOG_MODULE_REGISTER(behavior_rgbled, CONFIG_BEHAVIOR_RGBLED_LOG_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
static const struct behavior_parameter_value_metadata solid_rgbled_param1_values[] = {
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

static const struct behavior_parameter_value_metadata solid_rgbled_param2_values[] = {
    {
        .display_name = "Duration [msec]",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_RANGE,
        .range = {.min = MIN_DURATION_MSEC, .max = MAX_DURATION_MSEC},
    },
};

static const struct behavior_parameter_metadata_set solid_rgbled_metadata_set = {
    .param1_values = solid_rgbled_param1_values,
    .param1_values_len = ARRAY_SIZE(solid_rgbled_param1_values),
    .param2_values = solid_rgbled_param2_values,
    .param2_values_len = ARRAY_SIZE(solid_rgbled_param2_values),
};

static const struct behavior_parameter_metadata_set metadata_sets[] = {solid_rgbled_metadata_set};

static const struct behavior_parameter_metadata metadata = {
    .sets_len = ARRAY_SIZE(metadata_sets),
    .sets = metadata_sets,
};
#endif // IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)

static int on_solid_rgbled_binding_pressed(struct zmk_behavior_binding *binding,
                                           struct zmk_behavior_binding_event event) {
    ARG_UNUSED(event);

    if (binding->param1 > LED_WHITE) {
        LOG_ERR("Invalid color parameter: %d", binding->param1);
        return ZMK_BEHAVIOR_OPAQUE;
    }
    if (binding->param2 < MIN_DURATION_MSEC || MAX_DURATION_MSEC < binding->param2) {
        LOG_ERR("Invalid duration parameter: %d", binding->param2);
        return ZMK_BEHAVIOR_OPAQUE;
    }
    if (zmk_rgbled_widget_set_color(binding->param1, binding->param2) != 0) {
        LOG_ERR("Failed to set RGB LED color for color %d with duration %d", binding->param1, binding->param2);
        return ZMK_BEHAVIOR_OPAQUE;
    }
    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_solid_rgbled_binding_released(struct zmk_behavior_binding *binding,
                                            struct zmk_behavior_binding_event event) {
    ARG_UNUSED(binding);
    ARG_UNUSED(event);

    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api solid_rgbled_driver_api = {
    .binding_pressed = on_solid_rgbled_binding_pressed,
    .binding_released = on_solid_rgbled_binding_released,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .parameter_metadata = &metadata,
#endif // IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
};

#define SOLID_RGBLED_INST(n)                                             \
    BEHAVIOR_DT_INST_DEFINE(n,                                                  \
                            NULL,                                               \
                            NULL,                                               \
                            NULL,                                               \
                            NULL,                                               \
                            POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT,   \
                            &solid_rgbled_driver_api);

DT_INST_FOREACH_STATUS_OKAY(SOLID_RGBLED_INST)

#endif
