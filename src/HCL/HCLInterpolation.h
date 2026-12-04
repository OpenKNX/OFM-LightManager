#pragma once

#include "HCLTypes.h"

namespace HCL {

// =============================================================================
// Interpolation zwischen zwei Stützpunkten (a → b) zum Zeitpunkt t von span.
// Voraussetzung: 0 <= t <= span, span > 0.
// perceptual = false: linear; true: an die Wahrnehmung angepasst.
// =============================================================================

// Unter 0,1 % (DALI-Minimum, auch bei 0 %) ist die logarithmische Kurve nicht
// sinnvoll bzw. nicht definiert → linear.
constexpr uint16_t kMinPerceptualBrightnessFine = 10;

inline uint16_t interpolateLinear(uint16_t a, uint16_t b, int32_t t, int32_t span)
{
    return static_cast<uint16_t>(a + (static_cast<int32_t>(b) - a) * t / span);
}

/** Farbtemperatur in Kelvin; perceptual: linear in Mired (1.000.000 / K). */
inline uint16_t interpolateKelvin(uint16_t a, uint16_t b, int32_t t, int32_t span, bool perceptual)
{
    if (!perceptual || a == 0 || b == 0) return interpolateLinear(a, b, t, span);

    // 1/K = (1 - x)/a + x/b mit x = t/span, als Ganzzahl-Bruch und gerundet.
    const int64_t num = static_cast<int64_t>(a) * b * span;
    const int64_t den = static_cast<int64_t>(b) * (span - t) + static_cast<int64_t>(a) * t;
    return static_cast<uint16_t>((num + den / 2) / den);
}

/**
 * Helligkeit in 0,01-%-Schritten; perceptual: linear auf der logarithmischen
 * DALI-Kennlinie. Deren Konstanten kürzen sich heraus, es bleibt a * (b/a)^x.
 */
inline uint16_t interpolateBrightnessFine(uint16_t a, uint16_t b, int32_t t, int32_t span, bool perceptual)
{
    if (!perceptual || a < kMinPerceptualBrightnessFine || b < kMinPerceptualBrightnessFine)
        return interpolateLinear(a, b, t, span);

    const float x = static_cast<float>(t) / static_cast<float>(span);
    return static_cast<uint16_t>(lroundf(a * powf(static_cast<float>(b) / a, x)));
}

/**
 * Fällige Schritte einer Rampe mit ratePerMin (> 0), höchstens einmal je Sekunde,
 * damit schnelle Rampen den Bus nicht fluten. lastMs rückt nur um die Zeit der
 * gelieferten Schritte vor, der Rest sammelt sich an.
 */
constexpr uint32_t slewSteps(uint32_t ratePerMin, uint32_t nowMs, uint32_t& lastMs)
{
    const uint32_t deltaMs = nowMs - lastMs;
    if (deltaMs < 1000) return 0;
    const uint32_t steps = static_cast<uint32_t>(static_cast<uint64_t>(deltaMs) * ratePerMin / 60000);
    if (steps != 0) lastMs += static_cast<uint32_t>(static_cast<uint64_t>(steps) * 60000 / ratePerMin);
    return steps;
}

} // namespace HCL
