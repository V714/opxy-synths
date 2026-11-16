#include "core.h"
#include "audio/controls.h"
#include "audio/drive.h"
#include "audio/gain.h"
#include "audio/lowpass.h"
#include "audio/notch.h"
#include "audio/noise.h"
#include "audio/oscillator.h"
#include "audio/output.h"

namespace neuroform {

inline void resetVoice(Voice& voice, opxy::u32 voiceIndex) {
    voice.phase = 0;
    voice.lpState0 = 0;
    voice.offset = 0;
    voice.notchALow = 0;
    voice.notchABand = 0;
    voice.notchBLow = 0;
    voice.notchBBand = 0;
    voice.smoothFA = 0;
    voice.smoothFB = 0;
    voice.smoothWet = 0;
    // Xorshift32 requires a nonzero state.
    voice.noiseState = 0xA341316Cu ^ ((voiceIndex + 1u) * 0x9E3779B9u);
    if (voice.noiseState == 0u) voice.noiseState = 1u;
}

inline void initialize(Voice& voice, Shared&, opxy::u32 voiceIndex) {
    resetVoice(voice, voiceIndex);
}

inline void start(Voice& voice, Shared&, opxy::u32 voiceIndex) {
    resetVoice(voice, voiceIndex);
}

inline void destroy(Voice&, Shared&, opxy::u32) {}

inline void render(Voice& voice,
                   Shared&,
                   opxy::u32,
                   opxy::Output output,
                   opxy::Parameters parameters,
                   opxy::Pitch pitch) {
    const RenderSettings settings = prepareRenderSettings(parameters);
    initializeNotchSmoothing(voice, settings.notches);

    for (unsigned frame = 0; frame < opxy::block_frames; ++frame) {
        smoothNotchSettings(voice, settings.notches);

        opxy::i32 audio = generateReese(voice, settings.pmWave);
        audio = scaleReeseForLowpass(audio);
        audio = applyLowpass(audio, voice.lpState0);
        audio = boostDriveInput(audio);

        audio = addNoiseBeforeDrive(audio, voice.noiseState, settings.noiseGain);
        audio = applyDrive(audio, settings.driveAmount);

        const opxy::i32 filteredAudio = applyNotchPair(audio, voice);
        audio = mixNotchWetDry(audio, filteredAudio, voice.smoothWet);
        output[frame] = limitOutput(audio);

        advanceOscillators(voice, pitch[frame], settings.detuneFactor);
    }
}

}
