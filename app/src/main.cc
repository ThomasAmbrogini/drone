/*
 * Copyright (c) 2021 Nordic Semiconductor ASA
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/logging/log.h>
#include <zephyr/timing/timing.h>

#include <app/drivers/blink.h>

#include <zephyr/app_version.h>

#include "coco/print.hh"
#include "coco/types.hh"

LOG_MODULE_REGISTER(main, CONFIG_APP_LOG_LEVEL);

#define BLINK_PERIOD_MS_STEP 100U
#define BLINK_PERIOD_MS_MAX  1000U

const struct device* GlobalUartSerial = DEVICE_DT_GET(DT_NODELABEL(usart3));

namespace coco {
    void impl::_concept_print(const u8* String, int StringLen) {
//        for (int i = 0; i < StringLen; ++i) {
//            uart_poll_out(GlobalUartSerial,
//                    String[i]);
//        }
        uart_tx(GlobalUartSerial, String, StringLen, 1000000);
    }
} // namespace coco

int main(void)
{
    int ret;
    unsigned int period_ms = BLINK_PERIOD_MS_MAX;
    const struct device* blink{nullptr};

    timing_init();

    timing_start();
    timing_t start = timing_counter_get();
    LOG_INF("Zephyr Example Application %s\n", APP_VERSION_STRING);
    timing_t end = timing_counter_get();
    timing_stop();

    uint64_t cycles = timing_cycles_get(&start, &end);
    uint64_t ns = timing_cycles_to_ns(cycles);
    printk("printk took %llu ns (%llu cycles)\n", ns, cycles);

    if (!device_is_ready(GlobalUartSerial)) {
        LOG_ERR("Uart not ready!");
        return 0;
    }

    coco::concept_print2("\r\nCiao\r\n");
//    ret = {uart_tx(GlobalUartSerial, reinterpret_cast<const uint8_t*>("Prova"), 6, 100000)};
//    if (ret != 0) {
//        LOG_ERR("Error during the transmission %d", ret);
//        return 0;
//    }

        blink = DEVICE_DT_GET(DT_NODELABEL(blink_led));
    if (!device_is_ready(blink)) {
        LOG_ERR("Blink LED not ready");
        return 0;
    }

    const struct device *const pwm_dev = DEVICE_DT_GET(DT_NODELABEL(pwm1));
    if (!device_is_ready(pwm_dev)) {
        LOG_ERR("pwm device is not ready");
        return 0;
    }
    ret = pwm_get_cycles_per_sec(pwm_dev, 0, &cycles);
    LOG_INF("Return value of pwm_get_cycles_per_sec: %d\n", ret);
    LOG_INF("Num of cycles: %llu\n", cycles);

    ret = blink_off(blink);
    if (ret < 0) {
        LOG_ERR("Could not turn off LED (%d)", ret);
        return 0;
    }

    blink_set_period_ms(blink, period_ms);

    while (1) {
        k_sleep(K_MSEC(100));
    }

    return 0;
}

