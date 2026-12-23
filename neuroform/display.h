#pragma once
#include <opxy/ui/Drawing.hpp>
#include "visual/artwork.h"
namespace neuroform {
using Frame = opxy::draw::Frame<2, 16, artwork::node_count, 0, 16>;
struct Motion {
    opxy::i32 fromX,fromY,toX,toY,x,y,age,duration;
};
struct DisplayState {
    opxy::draw::NoteTracker notes;
    opxy::u32 seed,ready,track,serial,phase,tileSeed,eyeIntroAge;
    opxy::i32 parameters[4],vibration,gate,tileShade[4];
    Motion eyes,arms[3];
};
}
