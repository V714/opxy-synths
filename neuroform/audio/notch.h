#pragma once
#include "../core.h"
#include "neuroform_notch_map.h"
#include <opxy/math/Q31.hpp>

namespace neuroform {

inline opxy::i32 negateSaturated(opxy::i32 value) {
    return value == (-2147483647 - 1) ? 2147483647 : -value;
}

inline opxy::i32 applyNotch(opxy::i32 input,
                            opxy::i32& lowState,
                            opxy::i32& bandState,
                            opxy::i32 frequencyCoefficient,
                            unsigned dampingShift) {
    lowState = opxy::q31::add(lowState, opxy::q31::multiply(frequencyCoefficient, bandState));
    const opxy::i32 damping = bandState >> dampingShift;
    opxy::i32 output = opxy::q31::add(input, -damping);

    const opxy::i32 high = opxy::q31::add(output, negateSaturated(lowState));
    bandState = opxy::q31::add(bandState, opxy::q31::multiply(frequencyCoefficient, high));
    return output;
}

struct NotchTargets {
    opxy::i32 frequencyA;
    opxy::i32 frequencyB;
    opxy::i32 wet;
};

inline NotchTargets prepareNotchTargets(opxy::i32 parameter) {

    const opxy::u32 knob = static_cast<opxy::u32>(parameter) >> 16;
    const opxy::u32 index = (knob * 200u) >> 15;
    const opxy::u32 wet8 = kMapWet[index];

    NotchTargets targets;
    targets.frequencyA = kMapFA[index];
    targets.frequencyB = kMapFB[index];
    // Map wet 0..255 to Q31, with an explicit fully wet endpoint.
    targets.wet = wet8 == 255u ? 2147483647 : static_cast<opxy::i32>(wet8 << 23);
    return targets;
}

inline void initializeNotchSmoothing(Voice& voice, const NotchTargets& targets) {
    if (voice.smoothFA == 0) {
        voice.smoothFA = targets.frequencyA;
        voice.smoothFB = targets.frequencyB;
        voice.smoothWet = targets.wet;
    }
}

inline void smoothNotchSettings(Voice& voice, const NotchTargets& targets) {

    voice.smoothFA += (targets.frequencyA - voice.smoothFA) >> 7;
    voice.smoothFB += (targets.frequencyB - voice.smoothFB) >> 7;
    voice.smoothWet += (targets.wet - voice.smoothWet) >> 7;
}

inline opxy::i32 applyNotchPair(opxy::i32 input, Voice& voice) {
    opxy::i32 audio = applyNotch(input, voice.notchALow, voice.notchABand, voice.smoothFA, 1);
    audio = applyNotch(audio, voice.notchBLow, voice.notchBBand, voice.smoothFB, 1);
    return audio;
}

inline opxy::i32 mixNotchWetDry(opxy::i32 dry, opxy::i32 filtered, opxy::i32 wet) {
    const opxy::i32 difference = opxy::q31::add(filtered, negateSaturated(dry));
    return opxy::q31::add(dry, opxy::q31::multiply(difference, wet));
}

}
