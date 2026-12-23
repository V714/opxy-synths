#pragma once

#include "../core.h"
#include <opxy/math/Q31.hpp>

namespace neuroform {

constexpr opxy::i32 DRIVE_CEILING = 1006632960;

inline opxy::i32 boostSaturatorInput(opxy::i32 input) {
    const opxy::i32 doubled = opxy::q31::add(input, input);

    return opxy::q31::add(doubled, doubled);
}

inline opxy::i32 applySaturationCurve(opxy::i32 input) {
    if (input == 0)
        return 0;

    const bool negative = input < 0;

    // Absolute value without signed overflow.
    const opxy::u32 magnitude = negative ? static_cast<opxy::u32>(-static_cast<long long>(input))
                                         : static_cast<opxy::u32>(input);

    // The curve is flat at magnitudes of 0.25 and above.
    if (magnitude >= (1u << 29)) {
        return negative ? -DRIVE_CEILING : DRIVE_CEILING;
    }

    // t = 1 - 4 * abs(input)
    const opxy::i32 curvePosition = 2147483647 - static_cast<opxy::i32>(magnitude << 2);

    const opxy::i32 squared = opxy::q31::multiply(curvePosition, curvePosition);
    const opxy::i32 fourthPower = opxy::q31::multiply(squared, squared);

    // Output: 0.46875 * (1 - t^4).
    opxy::i32 shaped = (2147483647 - fourthPower) >> 1;
    shaped -= shaped >> 4;

    return negative ? -shaped : shaped;
}

// amountQ31: 0 = dry, maximum = wet.
inline opxy::i32 applyDrive(opxy::i32 input, opxy::i32 amountQ31) {
    if (amountQ31 <= 0)
        return input;
    const opxy::i32 wet = applySaturationCurve(boostSaturatorInput(input));

    if (amountQ31 == 2147483647)
        return wet;

    // Wet minus dry fits i32 for this curve.
    const opxy::i32 difference = static_cast<opxy::i32>(static_cast<long long>(wet) - input);

    return opxy::q31::add(input, opxy::q31::multiply(difference, amountQ31));
}

}
