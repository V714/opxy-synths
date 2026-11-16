#pragma once
#include "../core.h"
#include "notch.h"
#include "oscillator.h"
#include "noise.h"

namespace neuroform {

struct RenderSettings {
    opxy::u32 detuneFactor;
    PmSelection pmWave;
    NotchTargets notches;
    opxy::i32 driveAmount;
    opxy::u32 noiseGain;
};

inline RenderSettings prepareRenderSettings(opxy::Parameters parameters) {
    RenderSettings settings;

    settings.detuneFactor = detuneOffsetFactor(parameters[0]);
    const opxy::u32 morph = pmMorphIndex(parameters[0]);

    settings.pmWave = choosePmWave(morph, pmStyleIndex(parameters[1]));

    settings.notches = prepareNotchTargets(parameters[2]);
    settings.driveAmount = parameters[3];
    // Fold the fixed 16x noise gain into its level once per block.
    settings.noiseGain = noiseLevelFromDrive(parameters[3]) * 16u;
    return settings;
}

}
