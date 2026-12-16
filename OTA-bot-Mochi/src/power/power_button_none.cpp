/**
 * @file power_button_none.cpp
 * @brief No power-button backend: boards whose power is owned by hardware.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "power_button.h"
#include "../../pin_config.h"

#if !MOCHI_HAS_AXP2101 && !MOCHI_POWER_LATCH
// Boards such as the Guition 4848S040 power themselves through a charger IC
// and a physical slide switch: there is no MCU-controlled latch and no PMU
// power key to configure. Every entry point reports unavailable, setup()
// logs it as a soft fault, and the UI never offers a software shutdown.
bool power_button_init() { return false; }

bool power_button_poll(uint32_t) { return false; }

bool power_button_preview(uint32_t) { return false; }

bool power_button_prepare_sleep() { return false; }

bool power_button_sleep() { return false; }
#endif
