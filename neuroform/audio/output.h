#pragma once

#include "../core.h"

namespace neuroform {

inline opxy::i32 limitOutput(opxy::i32 input) {

    constexpr opxy::i32 LIMIT = 1073741823;

    if (input > LIMIT)
        return LIMIT;

    if (input < -LIMIT)
        return -LIMIT;

    return input;
}

}
