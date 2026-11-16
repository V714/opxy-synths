#pragma once
#include "../core.h"
#include "phase_modulation.h"

namespace neuroform {

inline opxy::u32 detuneOffsetFactor(opxy::i32 parameter) {
    const opxy::u32 detune = ((static_cast<opxy::u32>(parameter) >> 24) * 100u) >> 7;
    const opxy::u32 detunePosition = detune & 15u;
    const opxy::u32 distance = detunePosition < 8u ? 7u - detunePosition : detunePosition - 8u;
    return 64u + (distance << 4);
}

// Same half-amplitude saw as (sawFromPhase(phase) >> 1), with one shift.
inline opxy::i32 halfSawFromPhase(opxy::u32 phase) {
    return static_cast<opxy::i32>(phase >> 2) - 536870912;
}

inline opxy::i32 generateReese(
    const Voice& voice,
    const PmSelection& pmWave
) {
    const opxy::i32 sawOscillator =
        halfSawFromPhase(voice.phase);

    const opxy::i32 pmOscillator =
        readPmWave(
            voice.phase + voice.offset,
            pmWave
        );

    return (sawOscillator + pmOscillator) >> 1;
}

inline void advanceOscillators(Voice& voice, opxy::u32 pitchIncrement, opxy::u32 detuneFactor) {
    voice.phase += pitchIncrement;
    voice.offset += (pitchIncrement >> 12) * detuneFactor;
}

}
