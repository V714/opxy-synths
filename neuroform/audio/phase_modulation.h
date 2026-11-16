#pragma once
#include "../core.h"
#include "pm_styles_unified.h"

namespace neuroform {

inline opxy::u32 pmMorphIndex(opxy::i32 parameter) {
    // First Q31 value displayed as NEURO 9: ceil(9 * 32768 / 100) << 16.
    constexpr opxy::i32 PM_START = 193331200;
    if (parameter < PM_START)
        return 0u;
    return kPmMorphMap[static_cast<opxy::u32>(parameter) >> 24];
}

inline opxy::u32 pmStyleIndex(opxy::i32 parameter) {
    // Match SDK enum captions and encoder stepping exactly (Q31 -> Q15).
    const opxy::u32 knob = static_cast<opxy::u32>(parameter) >> 16;
    return (knob * 9u) >> 15;
}

struct PmSelection {
    const short* samples;
    bool useAnalyticSaw;
};

inline PmSelection choosePmWave(opxy::u32 morphIndex, opxy::u32 styleIndex) {
    const opxy::u32 index = kPmUnifiedMap[styleIndex][morphIndex & 15u];
    return {kPmUnified[index], index == 0u};
}

inline opxy::i32 readPmWave(opxy::u32 phase, const PmSelection& wave) {
    // The base waveform is a saw: keep its detuned phase without LUT steps.
    if (wave.useAnalyticSaw)
        return static_cast<opxy::i32>(phase >> 2) - 536870912;

    // int16 to quarter-scale Q31; multiplying keeps negative samples defined.
    return static_cast<opxy::i32>(wave.samples[phase >> 25]) * 16384;
}

}
