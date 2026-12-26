#include <zephyr/kernel.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/logging/log.h>
#include <zephyr/timing/timing.h>

#include <app/drivers/blink.h>

#include <zephyr/app_version.h>

LOG_MODULE_REGISTER(main, CONFIG_APP_LOG_LEVEL);

#define BLINK_PERIOD_MS_STEP 100U
#define BLINK_PERIOD_MS_MAX  1000U

int main(void)
{
    timing_init();

    const struct device *const PWMDev = DEVICE_DT_GET(DT_NODELABEL(pwm1));
    if (!device_is_ready(PWMDev)) {
        LOG_ERR("pwm device is not ready");
        return 0;
    }
    uint64_t Cycles{};
    int Ret = pwm_get_cycles_per_sec(PWMDev, 1, &Cycles);
    LOG_INF("Return value of pwm_get_cycles_per_sec: %d\n", Ret);
    LOG_INF("Num of cycles: %llu\n", Cycles);

    Ret = pwm_set(PWMDev, 1, PWM_MSEC(20), PWM_MSEC(1), 0);
    LOG_INF("Return of the set cycles operation: %d\n", Ret);

    Ret = pwm_get_cycles_per_sec(PWMDev, 1, &Cycles);
    LOG_INF("Return value of pwm_get_cycles_per_sec after setting: %d\n", Ret);
    LOG_INF("Num of cycles after setting: %llu\n", Cycles);

    const struct device* Blink{DEVICE_DT_GET(DT_NODELABEL(blink_led))};
    if (!device_is_ready(Blink)) {
        LOG_ERR("Blink LED not ready");
        return 0;
    }
    Ret = blink_off(Blink);
    if (Ret < 0) {
        LOG_ERR("Could not turn off LED (%d)", Ret);
        return 0;
    }

    uint32_t PeriodMs = BLINK_PERIOD_MS_MAX;
    blink_set_period_ms(Blink, PeriodMs);

    const struct device* IMUDev{DEVICE_DT_GET(DT_NODELABEL(imu))};
    if(!device_is_ready(IMUDev)) {
        LOG_ERR("IMU device is not ready");
        return 0;
    }

    while (1) {
        k_sleep(K_MSEC(100));

        Ret = sensor_sample_fetch(IMUDev);
        if (Ret != 0) {
            LOG_ERR("Impossible to read from IMU");
            return 0;
        }

        sensor_value IMUGyroXReading{};
        Ret = sensor_channel_get(IMUDev, SENSOR_CHAN_GYRO_X, &IMUGyroXReading);
        if (Ret != 0) {
            LOG_ERR("Impossible reading from the IMU device");
            return 0;
        }

        LOG_INF("Sensor reading: %d %d\n", IMUGyroXReading.val1, IMUGyroXReading.val2);
    }

    return 0;
}

