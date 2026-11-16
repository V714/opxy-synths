#pragma once
#include "../core.h"

namespace neuroform {

inline opxy::i32 applyLowpass(opxy::i32 input, opxy::i32& state) {
    state += (input - state) >> 1;
    return state;
}

}
