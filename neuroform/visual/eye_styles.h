#pragma once

#include "../core.h"

namespace neuroform { namespace visual {

// Enum order: core, slime, growl, claw, pulse, cyber, fangs, crush, hive.

static const opxy::u16 kEyePupilScaleQ10[9] = {
    1024, 960, 900, 850, 920, 900, 860, 820, 880
};

inline opxy::u32 eyeStyleIndex(opxy::i32 parameter) {
    const opxy::u32 knob = static_cast<opxy::u32>(parameter) >> 16;
    return (knob * 9u) >> 15;
}

}}
