/*
 * Copyright (c) 2026 Tano Karbou (github: karbou12 / X: @karbou_12)
 *
 * SPDX-License-Identifier: MIT
 */

#define DT_DRV_COMPAT zmk_behavior_rgbled_wrapper

#include <zephyr/device.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>
#include <drivers/behavior.h>

#include <zmk/behavior.h>
#include <zmk_rgbled_widget/widget.h>

LOG_MODULE_DECLARE(behavior_rgbled, CONFIG_BEHAVIOR_RGBLED_LOG_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

enum behavior_rgbled_wrapper_type {
    BEHAVIOR_RGBLED_WRAPPER_TYPE_SOLID,
    BEHAVIOR_RGBLED_WRAPPER_TYPE_BLINK,
};

struct behavior_rgbled_wrapper_config {
    struct zmk_behavior_binding target_binding;
    const uint32_t *keycodes;
    uint32_t keycode_count;
    enum zmk_rgbled_widget_color color;
    enum behavior_rgbled_wrapper_type type;
    uint32_t duration_ms;
    uint8_t count;
};

struct behavior_rgbled_wrapper_data {
    uint32_t active_presses;
};

static const struct device *get_device(struct zmk_behavior_binding *binding) {
    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    if (dev == NULL) {
        LOG_ERR("Failed to find RGB LED wrapper behavior %s",
                binding->behavior_dev);
    }
    return dev;
}

static int invoke_target(const struct behavior_rgbled_wrapper_config *cfg,
                         struct zmk_behavior_binding *binding,
                         struct zmk_behavior_binding_event event,
                         bool pressed) {
    struct zmk_behavior_binding target_binding = cfg->target_binding;
    target_binding.param1 = binding->param1;
    target_binding.param2 = binding->param2;

    int err = zmk_behavior_invoke_binding(&target_binding, event, pressed);
    if (err < 0) {
        LOG_ERR("Failed to invoke wrapped behavior %s (err %d)",
                target_binding.behavior_dev, err);
    }
    return err;
}

static bool is_keycode_allowed(const struct behavior_rgbled_wrapper_config *cfg,
                               struct zmk_behavior_binding *binding) {
    for (uint32_t i = 0; i < cfg->keycode_count; i++) {
        if (cfg->keycodes[i] == binding->param1) {
            return true;
        }
    }

    return cfg->keycode_count == 0;
}

static int set_color(enum zmk_rgbled_widget_color color, uint32_t duration_ms) {
    int err = zmk_rgbled_widget_set_color(color, duration_ms);
    if (err != 0) {
        LOG_ERR("Failed to queue RGB LED wrapper color %d (err %d)", color,
                err);
    }
    return err;
}

static int indicate(const struct behavior_rgbled_wrapper_config *cfg) {
    switch (cfg->type) {
    case BEHAVIOR_RGBLED_WRAPPER_TYPE_SOLID:
        return set_color(cfg->color, cfg->duration_ms);
    case BEHAVIOR_RGBLED_WRAPPER_TYPE_BLINK: {
        int err = zmk_rgbled_widget_blink_color(cfg->color, cfg->count);
        if (err != 0) {
            LOG_ERR("Failed to queue RGB LED wrapper blink color %d with count "
                    "%d (err %d)",
                    cfg->color, cfg->count, err);
        }
        return err;
    }
    }

    LOG_ERR("Invalid RGB LED wrapper type %d", cfg->type);
    return -EINVAL;
}

static int
on_rgbled_wrapper_binding_pressed(struct zmk_behavior_binding *binding,
                                  struct zmk_behavior_binding_event event) {
    const struct device *dev = get_device(binding);
    if (dev == NULL) {
        return -ENODEV;
    }

    const struct behavior_rgbled_wrapper_config *cfg = dev->config;
    struct behavior_rgbled_wrapper_data *data = dev->data;
    bool indicate_key = is_keycode_allowed(cfg, binding);
    int err = invoke_target(cfg, binding, event, true);
    if (err < 0) {
        return err;
    }

    if (!indicate_key) {
        return err;
    }

    data->active_presses++;
    indicate(cfg);
    return err;
}

static int
on_rgbled_wrapper_binding_released(struct zmk_behavior_binding *binding,
                                   struct zmk_behavior_binding_event event) {
    const struct device *dev = get_device(binding);
    if (dev == NULL) {
        return -ENODEV;
    }

    const struct behavior_rgbled_wrapper_config *cfg = dev->config;
    struct behavior_rgbled_wrapper_data *data = dev->data;
    bool indicate_key = is_keycode_allowed(cfg, binding);
    int err = invoke_target(cfg, binding, event, false);
    if (!indicate_key) {
        return err;
    }

    if (data->active_presses == 0) {
        LOG_ERR("Received RGB LED wrapper release without an active press");
        if (cfg->type == BEHAVIOR_RGBLED_WRAPPER_TYPE_SOLID) {
            set_color(ZMK_RGBLED_WIDGET_USE_LAYER_COLOR,
                      ZMK_RGBLED_WIDGET_DURATION_FOREVER);
        }
        return err < 0 ? err : -EINVAL;
    }

    data->active_presses--;
    if (cfg->type == BEHAVIOR_RGBLED_WRAPPER_TYPE_SOLID) {
        if (data->active_presses > 0) {
            set_color(cfg->color, cfg->duration_ms);
        } else {
            set_color(ZMK_RGBLED_WIDGET_USE_LAYER_COLOR,
                      ZMK_RGBLED_WIDGET_DURATION_FOREVER);
        }
    }
    return err;
}

static const struct behavior_driver_api rgbled_wrapper_driver_api = {
    .binding_pressed = on_rgbled_wrapper_binding_pressed,
    .binding_released = on_rgbled_wrapper_binding_released,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .get_parameter_metadata = zmk_behavior_get_empty_param_metadata,
#endif // IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
};

#define RGBLED_WRAPPER_KEYCODE_ENTRY(idx, n)                                   \
    DT_INST_PROP_BY_IDX(n, keycodes, idx)

#define RGBLED_WRAPPER_INST(n)                                                 \
    static const uint32_t                                                      \
        behavior_rgbled_wrapper_keycodes_##n[DT_INST_PROP_LEN(n, keycodes) +   \
                                             1] = {                            \
            0, LISTIFY(DT_INST_PROP_LEN(n, keycodes),                          \
                       RGBLED_WRAPPER_KEYCODE_ENTRY, (, ), n)};                \
    BUILD_ASSERT(DT_INST_PROP(n, duration_ms) >= 0 &&                          \
                     DT_INST_PROP(n, duration_ms) <= 5000,                     \
                 "RGB LED wrapper duration-ms must be between 0 and 5000");    \
    static const struct behavior_rgbled_wrapper_config                         \
        behavior_rgbled_wrapper_config_##n = {                                 \
            .target_binding =                                                  \
                {                                                              \
                    .behavior_dev =                                            \
                        DEVICE_DT_NAME(DT_INST_PHANDLE(n, target)),            \
                },                                                             \
            .keycodes = &behavior_rgbled_wrapper_keycodes_##n[1],              \
            .keycode_count = DT_INST_PROP_LEN(n, keycodes),                    \
            .color = DT_INST_PROP(n, color),                                   \
            .type = DT_INST_ENUM_IDX(n, type),                                 \
            .duration_ms = DT_INST_PROP(n, duration_ms),                       \
            .count = DT_INST_PROP(n, count),                                   \
    };                                                                         \
    static struct behavior_rgbled_wrapper_data                                 \
        behavior_rgbled_wrapper_data_##n = {};                                 \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, &behavior_rgbled_wrapper_data_##n,  \
                            &behavior_rgbled_wrapper_config_##n, POST_KERNEL,  \
                            CONFIG_KERNEL_INIT_PRIORITY_DEFAULT,               \
                            &rgbled_wrapper_driver_api);

DT_INST_FOREACH_STATUS_OKAY(RGBLED_WRAPPER_INST)

#endif
