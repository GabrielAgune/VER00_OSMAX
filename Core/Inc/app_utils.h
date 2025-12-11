// app_utils.h
#pragma once
#include <stdint.h>

static inline uint8_t increase(uint8_t value, uint8_t maxValue) {
    value++;
    if (value >= maxValue) value = 0;
    return value;
}

static inline uint8_t decrease(uint8_t value, uint8_t maxValue) {
    if (value == 0) value = maxValue - 1;
    else            value--;
    return value;
}

static inline float step_Increase(float v, float step, float min, float max) {
    v += step;
    if (v > max) v = min;
    return v;
}
static inline float step_Decrease(float v, float step, float min, float max) {
    v -= step;
    if (v < min) v = max;
    return v;
}