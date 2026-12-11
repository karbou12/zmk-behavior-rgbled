# Copyright (c) 2026 Tano Karbou (github: karbou12 / X: @karbou_12)
# SPDX-License-Identifier: MIT

if(CONFIG_ZMK_RGBLED_BEHAVIOR)
    zephyr_library()
    zephyr_include_directories(
        include
    )
    zephyr_library_sources(
        src/behaviors/behavior_rgbled_blink.c
        src/behaviors/behavior_rgbled_solid.c
    )
endif()
