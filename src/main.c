#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

/* Get device handle from DT */
#define ICM45686_NODE DT_NODELABEL(icm45686)
static const struct device *icm_dev = DEVICE_DT_GET(ICM45686_NODE);

int main(void)
{
    struct sensor_value accel[3], gyro[3];

    if (!device_is_ready(icm_dev)) {
        LOG_ERR("ICM45686 device not ready");
        return 0;
    }

    LOG_INF("ICM45686 initialized");

    while (1) {
        if (sensor_sample_fetch(icm_dev) < 0) {
            LOG_ERR("Sample fetch error");
            k_sleep(K_MSEC(500));
            continue;
        }

        sensor_channel_get(icm_dev, SENSOR_CHAN_ACCEL_XYZ, accel);
        sensor_channel_get(icm_dev, SENSOR_CHAN_GYRO_XYZ, gyro);

        float ax = (float)sensor_value_to_double(&accel[0]);
        float ay = (float)sensor_value_to_double(&accel[1]);
        float az = (float)sensor_value_to_double(&accel[2]);

        float gx = (float)sensor_value_to_double(&gyro[0]);
        float gy = (float)sensor_value_to_double(&gyro[1]);
        float gz = (float)sensor_value_to_double(&gyro[2]);

        LOG_INF("Accel [X:%.3f m/s^2  Y:%.3f m/s^2  Z:%.3f m/s^2]", (double)ax, (double)ay, (double)az);
        LOG_INF("Gyro  [X:%.3f dps   Y:%.3f dps   Z:%.3f dps]", (double)gx, (double)gy, (double)gz);

        k_sleep(K_MSEC(500));
    }
    return 0;
}
