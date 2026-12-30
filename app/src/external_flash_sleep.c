/*
 * Copyright (c) 2026 The ZMK Contributors
 *
 * SPDX-License-Identifier: MIT
 */

#define DT_DRV_COMPAT nordic_qspi_nor

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/init.h>
#include <zephyr/pm/device.h>

#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

// The flash driver wakes the chip when it starts and only puts it back to sleep when it is
// suspended, which otherwise happens on deep sleep or soft off alone. The driver wakes the chip
// again on the next boot, so there is nothing to undo here.
static int external_flash_sleep(void) {
    const struct device *flash = DEVICE_DT_INST_GET(0);

    if (!device_is_ready(flash)) {
        LOG_WRN("External flash is not ready, leaving it as it is");
        return 0;
    }

    const int err = pm_device_action_run(flash, PM_DEVICE_ACTION_SUSPEND);
    if (err < 0) {
        LOG_ERR("Failed to put the external flash to sleep (%d)", err);
    }

    return 0;
}

SYS_INIT(external_flash_sleep, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
