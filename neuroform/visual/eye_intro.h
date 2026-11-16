#pragma once
#include "../display.h"

namespace neuroform { namespace eye_intro {

const opxy::u32 duration = 307; // Approximately 0.3 seconds in Q10.

inline void advance(DisplayState& state, opxy::i32 elapsed, bool fresh, bool reducedMotion) {
    if (reducedMotion) state.eyeIntroAge = duration;
    else if (!fresh) {
        const opxy::u32 next = state.eyeIntroAge + static_cast<opxy::u32>(elapsed);
        state.eyeIntroAge = next < duration ? next : duration;
    }
}

inline void apply(const DisplayState& state, Frame& frame) {
    using namespace opxy::draw;
    if (state.eyeIntroAge >= duration) return;
    const opxy::i32 t = static_cast<opxy::i32>(state.eyeIntroAge * unit / duration);
    const opxy::i32 amount = t * t / unit * (3 * unit - 2 * t) / unit;
    for (opxy::u32 i = 0; i < artwork::node_count; ++i) {
        const int kind = artwork::nodes[i].kind;
        if (kind < 2 || kind > 5) continue;
        auto& node = frame.nodes[i];
        if (node.x == hidden_x * unit && node.y == hidden_y * unit) continue;
        if (!amount) hide(frame, i);
        else {
            node.scale = node.scale * amount / unit;
            if (node.scale < 1) node.scale = 1;
        }
    }
}

}}
