#pragma once
#include "../core.h"

namespace neuroform {

inline opxy::i32 scaleReeseForLowpass(opxy::i32 audio) {
    return audio >> 2;
}

inline opxy::i32 boostDriveInput(opxy::i32 audio) {
    // Fixed gain: the preceding Reese and lowpass stages keep 16x within i32.
    return audio * 16;
}

}
