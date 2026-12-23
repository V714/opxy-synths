#pragma once
#include <opxy/hardware/AudioFormat.hpp>

namespace neuroform {

struct Voice {
    opxy::u32 phase;
    opxy::u32 offset;
    opxy::i32 lpState0;
    opxy::i32 notchALow;
    opxy::i32 notchBLow;
    opxy::i32 notchABand;
    opxy::i32 notchBBand;
    opxy::i32 smoothFA;
    opxy::i32 smoothFB;
    opxy::i32 smoothWet;
    opxy::u32 noiseState;
};

struct Shared {};

}
