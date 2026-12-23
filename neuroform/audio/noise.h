#pragma once
#include "../core.h"
#include <opxy/math/Q31.hpp>

namespace neuroform {

// Fourth knob -> noise amplitude: round(81 * (knob / max)^4).
static const unsigned char kNoiseLevel[128] = {
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   2,
      2,   2,   2,   2,   2,   2,   3,   3,   3,   3,   4,   4,   4,   4,   5,   5,
      5,   6,   6,   6,   7,   7,   7,   8,   8,   9,   9,  10,  10,  11,  12,  12,
     13,  13,  14,  15,  16,  16,  17,  18,  19,  20,  20,  21,  22,  23,  24,  25,
     26,  28,  29,  30,  31,  32,  34,  35,  36,  38,  39,  41,  42,  44,  46,  47,
     49,  51,  53,  54,  56,  58,  60,  62,  65,  67,  69,  71,  74,  76,  78,  81
};

inline opxy::u32 noiseLevelFromDrive(opxy::i32 driveParameter) {
    // SDK parameter is signed Q31 in [0, 0x7FFFFFFF].
    return kNoiseLevel[static_cast<opxy::u32>(driveParameter) >> 24];
}

inline opxy::i32 addNoiseBeforeDrive(
    opxy::i32 input,
    opxy::u32& noiseState,
    opxy::u32 gain
) {
    if (gain == 0u) return input;

    opxy::u32 x = noiseState;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    noiseState = x;

    // Signed 16-bit white-noise sample in [-32768, 32767].
    const opxy::i32 centered = static_cast<opxy::i32>(x >> 16) - 32768;

    // Gain is prepared once per block: level8 * 16, at most 1296.
    // Noise peak at maximum remains approx 0.0198 of full-scale Q31.
    // Both intermediate and result fit safely in signed 32-bit.
    const opxy::i32 noise =
        centered * static_cast<opxy::i32>(gain);

    return opxy::q31::add(input, noise);
}

}
