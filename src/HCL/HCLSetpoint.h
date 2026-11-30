#pragma once

#include <Arduino.h>
#include "HCLTypes.h"

namespace HCL {

/**
 * @brief Represents a single HCL setpoint with time, color temperature and brightness
 */
struct Setpoint {
    uint16_t timeMinutes;  // Time of day in minutes since midnight (0-1439)
    uint16_t kelvin;       // Color temperature in Kelvin (1000-20000)
    uint8_t brightness;    // Brightness in percent (0-100)
    
    /**
     * @brief Default constructor
     */
    Setpoint() : timeMinutes(0), kelvin(4000), brightness(100) {}
    
    /**
     * @brief Constructor with values
     */
    Setpoint(uint16_t time, uint16_t k, uint8_t b)
        : timeMinutes(time), kelvin(k), brightness(b) {}

    /**
     * @brief Check if setpoint is valid
     */
    bool isValid() const {
        return timeMinutes < 1440 && kelvin >= 1000 && kelvin <= 20000 && brightness <= 100;
    }
};

/**
 * @brief Interpolated values at a specific time
 */
struct InterpolatedValue {
    uint16_t kelvin;
    uint8_t brightness;       // Whole percent (0-100), derived from brightnessFine
    uint16_t brightnessFine;  // 0.01 % steps (0-10000)
    
    InterpolatedValue() : kelvin(4000), brightness(100), brightnessFine(kMaxBrightnessFine) {}
    InterpolatedValue(uint16_t k, uint8_t b) : kelvin(k), brightness(b), brightnessFine(static_cast<uint16_t>(b * 100)) {}

    /** Set the brightness in 0.01 % steps and keep the whole percent in sync. */
    void setBrightnessFine(uint16_t fine)
    {
        brightnessFine = fine;
        brightness     = fineToPercent(fine);
    }
};

} // namespace HCL
