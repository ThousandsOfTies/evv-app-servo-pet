#ifndef EVV_SERVO_PET_CONFIG_H
#define EVV_SERVO_PET_CONFIG_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define EVV_CONFIG_PATH_MAX 512
#define EVV_CONFIG_NAME_MAX 64
#define EVV_CONFIG_ROLE_MAX 96
#define EVV_MAX_SERVOS 16
#define EVV_SERVO_MIN_PULSE_US 500U
#define EVV_SERVO_MAX_PULSE_US 2500U
#define EVV_SERVO_MAX_RATE_US_PER_S 5000U

struct evv_i2c_config {
    char name[EVV_CONFIG_NAME_MAX];
    char device[EVV_CONFIG_PATH_MAX];
    uint8_t address;
};

struct evv_servo_calibration {
    char name[EVV_CONFIG_NAME_MAX];
    char role[EVV_CONFIG_ROLE_MAX];
    uint8_t channel;
    int direction;
    uint32_t min_us;
    uint32_t neutral_us;
    uint32_t max_us;
    uint32_t max_rate_us_per_s;
    bool calibrated;
};

struct evv_servo_config {
    struct evv_servo_calibration servos[EVV_MAX_SERVOS];
    size_t count;
};

int evv_load_i2c_config(const char *path, struct evv_i2c_config *config,
                        char *error, size_t error_size);
int evv_load_servo_config(const char *path, struct evv_servo_config *config,
                          char *error, size_t error_size);

const struct evv_servo_calibration *
evv_find_servo(const struct evv_servo_config *config, const char *name);

#endif
