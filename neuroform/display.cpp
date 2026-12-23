// The visual design and animation code were vibe-coded with AI assistance.
#include "display.h"
#include "visual/eye_intro.h"
#include "visual/eye_styles.h"
namespace neuroform {
using opxy::i32;
using opxy::u32;
namespace visual {
using namespace opxy::draw;
inline i32 absolute(i32 x) { return x<0?-x:x; }
inline u32 random(DisplayState& s) {
    u32 x=s.seed; x^=x<<13; x^=x>>17; x^=x<<5; return s.seed=x;
}
inline i32 range(DisplayState& s,i32 lo,i32 hi) { return lo+static_cast<i32>(random(s)%static_cast<u32>(hi-lo+1)); }
inline i32 choice(i32 q31,i32 count) { return clamp(((q31<0?0:q31)>>16)*count/32768,0,count-1); }
inline void amount_caption(Frame& frame,u32 position,i32 parameter) {
    const i32 value=choice(parameter,100);
    char caption[3]={};u32 at=0;
    if(value>=10)caption[at++]=static_cast<char>('0'+value/10);
    caption[at]=static_cast<char>('0'+value%10);
    opxy::draw::header(frame,position,caption);
}
// State keeps the original artwork roles: NEURO, VOID, FRACTURE, OVERLOAD.
// Physical controls are NEURO, FRACTURE, VOID, OVERLOAD in Neuroform.
inline i32 parameter_target(const opxy::SynthScreenInput& input,u32 visualControl) {
    if(visualControl==0)return choice(input.position(0),100)*unit;
    if(visualControl==1)return choice(input.position(2),100)*unit;
    // Keep limb rotation neutral; PM styles select eye shapes separately.
    if(visualControl==2)return 49*unit;
    // Stretch the original upper half (50..100%) across the full GUI control.
    const i32 visualDrive=(input.position(3)>>1)+1073741824;
    return choice(visualDrive,99)*unit;
}
inline void target(Motion& m,i32 x,i32 y,i32 duration) {
    m.fromX=m.x; m.fromY=m.y; m.toX=x; m.toY=y; m.age=0; m.duration=duration;
}
inline void advance(Motion& m,i32 dt) {
    m.age=clamp(m.age+dt,0,m.duration);
    const i32 t=m.duration?m.age*unit/m.duration:unit;
    const i32 ease=t*t/unit*(3*unit-2*t)/unit;
    m.x=m.fromX+(m.toX-m.fromX)*ease/unit;
    m.y=m.fromY+(m.toY-m.fromY)*ease/unit;
}
inline void eye_target(DisplayState& s) {
    // Rejection sampling in an ellipse, bounded even on a damaged PRNG state.
    i32 x=0,y=0;
    for(i32 n=0;n<8;++n) {
        x=range(s,-unit,unit); y=range(s,-unit,unit);
        if(x*x+y*y<=unit*unit)break;
        x=0;y=0;
    }
    target(s.eyes,4*x,3*y,range(s,1024,4096));
}
// All nine permutations that change every tile while retaining four distinct
// greys. One visual-only PRNG step per observed note, never per audio sample.
static const unsigned char tile_orders[9][4]={
    {1,0,3,2},{1,2,3,0},{1,3,0,2},{2,0,3,1},{2,3,0,1},
    {2,3,1,0},{3,0,1,2},{3,2,0,1},{3,2,1,0}};
inline void randomize_tiles(DisplayState& s) {
    u32 x=s.tileSeed;x^=x<<13;x^=x>>17;x^=x<<5;s.tileSeed=x;
    const u32 order=x%9u;
    const i32 previous[4]={s.tileShade[0],s.tileShade[1],s.tileShade[2],s.tileShade[3]};
    for(u32 i=0;i<4;++i)s.tileShade[i]=previous[tile_orders[order][i]];
}
inline i32 approach(i32 x,i32 goal,i32 step) {
    return x<goal?clamp(x+step,x,goal):clamp(x-step,goal,x);
}

}
inline void display_reset(DisplayState& state) { state=DisplayState{}; }
inline void display(DisplayState& s,const opxy::SynthScreenInput& input,Frame& frame) {
    using namespace opxy::draw;
    using namespace visual;
    const i32 dt=clamp(input.elapsed(),0,102); // bound discontinuities to 100 ms
    const bool fresh=!s.ready || s.track!=input.track().firmwareIndex();
    if(fresh) {
        display_reset(s);s.ready=1;s.track=input.track().firmwareIndex();s.serial=input.noteSerial();
        s.seed=0x6e657572u^(input.track().firmwareIndex()*0x9e3779b9u)^input.noteSerial();
        if(!s.seed)s.seed=1;
        s.tileSeed=s.seed^0x74696c65u;if(!s.tileSeed)s.tileSeed=1;
        for(u32 i=0;i<4;++i)s.tileShade[i]=3-static_cast<i32>(i);
        for(u32 i=0;i<4;++i)s.parameters[i]=parameter_target(input,i);

        target(s.eyes,0,0,range(s,1024,4096));
        for(u32 i=0;i<3;++i)target(s.arms[i],0,0,range(s,819,2048));
    }
    eye_intro::advance(s,dt,fresh,input.reducedMotion()!=0);
    const auto events=s.notes.update(input);
    const bool held=input.heldNotes().valueOr(opxy::draw::notes_unavailable)<=128 && input.heldNotes().valueOr(opxy::draw::notes_unavailable)!=0;
    const bool started=!fresh && s.serial!=input.noteSerial();
    s.serial=input.noteSerial();
    if(events.hold_started || started) {
        randomize_tiles(s);
        target(s.eyes,0,0,82);
        // Retriggers preserve the vibration phase and never jerk a settled arm.
        for(u32 i=0;i<3;++i)if(s.arms[i].toX!=0)target(s.arms[i],0,0,82);
    }
    if(events.hold_ended) {
        target(s.eyes,0,0,range(s,1024,4096));
        for(u32 i=0;i<3;++i)target(s.arms[i],0,0,154);
    }
    for(u32 i=0;i<4;++i) {
        const i32 goal=parameter_target(input,i);
        if(input.reducedMotion())s.parameters[i]=goal;
        else s.parameters[i]+=(goal-s.parameters[i])*dt/102;
    }
    if(input.reducedMotion()) {
        s.eyes=Motion{};for(u32 i=0;i<3;++i)s.arms[i]=Motion{};
        s.vibration=0;s.phase=0;s.gate=held?unit:0;
    } else {
        advance(s.eyes,dt);
        if(!held && s.eyes.age>=s.eyes.duration)eye_target(s);
        for(u32 i=0;i<3;++i) {
            advance(s.arms[i],dt);
            if(!held && !s.vibration && s.arms[i].age>=s.arms[i].duration)
                target(s.arms[i],range(s,0,3*unit),0,range(s,819,2048));
        }
        s.vibration=approach(s.vibration,held?unit:0,dt*unit/(held?82:154));
        s.gate=approach(s.gate,held?unit:0,dt*unit/(held?82:205));
        s.phase=(s.phase+static_cast<u32>(dt*6))%unit;

    }
    const i32 morph=s.parameters[0],notch=s.parameters[1],character=s.parameters[2],drive=s.parameters[3];
    const u32 pmStyle=eyeStyleIndex(input.position(1));
    const i32 ringStage=clamp(morph/(25*unit),0,3);
    const i32 ringFraction=(morph-ringStage*25*unit)/(ringStage==3?24:25);
    for(u32 eye=0;eye<2;++eye) {
        auto& outline=frame.paths[eye];
        outline.key=1+static_cast<u32>(morph);
        for(u32 point=0;point<16;++point) {
            const auto& a=artwork::ring_shape[ringStage][eye][point];
            const auto& b=artwork::ring_shape[ringStage+1][eye][point];
            // NEURO morphs only the surrounding outline. Intro scales its node.
            outline.points[point].x=(a[0]+(b[0]-a[0])*ringFraction/unit)*19/21;
            outline.points[point].y=(a[1]+(b[1]-a[1])*ringFraction/unit)*19/21;
        }
    }
    const i32 pupil=absolute(drive-49*unit)/49;
    // Keep ring stroke scaling unchanged; enlarge only the white eyes and pupils.
    const i32 ringScale=1351+270*pupil/unit;
    const i32 eyeScale=ringScale*110/100;
    const i32 charAngle=(character-49*unit)*60/(49*unit);
    const Turn limbRotation=rotation(charAngle);
    i32 limbLift[3];
    for(u32 limb=0;limb<3;++limb) {
        const auto& extent=artwork::limb_extent[limb];
        // Common upward compensation preserves each joint and the original
        // lower bound, while the root itself never rotates.
        limbLift[limb]=(absolute(limbRotation.sin)*extent[0]+(unit-limbRotation.cos)*extent[1]+unit-1)/unit;
    }
    const i32 poseIndex=clamp(notch/unit,0,99),nextPose=poseIndex<99?poseIndex+1:poseIndex;
    const i32 poseFraction=notch%unit;
    i32 blockPose[8][3];
    for(u32 block=0;block<8;++block)for(u32 axis=0;axis<3;++axis) {
        const i32 a=artwork::notch_pose[poseIndex][block][axis];
        const i32 b=artwork::notch_pose[nextPose][block][axis];
        blockPose[block][axis]=a+(b-a)*poseFraction/unit;
    }
    const i32 eyeVibration=sine(static_cast<i32>(s.phase)*7200/unit)*s.vibration/unit;
    for(u32 i=0;i<artwork::node_count;++i) {
        const auto& n=artwork::nodes[i];
        i32 x=n.x,y=n.y,scale=unit;Turn rot={unit,0};u32 shadeIndex=0;Paint paint=opxy::draw::Paint::keep;
        if(n.kind==0) {
            x+=blockPose[n.limb][0];y+=blockPose[n.limb][1];
            rot=rotation(blockPose[n.limb][2]);
        } else if(n.kind==1) {
            if(n.segment) {
                rot=limbRotation;
                const auto& joint=artwork::limb_joint[n.limb];
                const i32 dx=n.x-joint[0],dy=n.y-joint[1];
                x=joint[0]+floor_q10(rot.cos*dx-rot.sin*dy);
                y=joint[1]+floor_q10(rot.sin*dx+rot.cos*dy);
            }
            const i32 lift=limbLift[n.limb];
            const i32 wave=(unit+sine(static_cast<i32>((s.phase+n.limb*341)%unit)*3600/unit))/2;
            const i32 idle=s.arms[n.limb].x;
            const i32 vibrate=wave*s.vibration/unit;
            // Translate the entire limb, including its root, by the same Y offset.
            y-=lift+idle+vibrate;
        } else if(n.kind>=2 && n.kind<=4) {
            if((n.kind==2 || n.kind==4) && static_cast<u32>(n.reserved)!=pmStyle) {
                hide(frame,i);continue;
            }
            x+=s.eyes.x+eyeVibration;y+=s.eyes.y;scale=eyeScale;
            if(n.kind==3){hide(frame,i);continue;}
            if(n.kind==4) {
                if(pupil<=1){hide(frame,i);continue;}
                scale=eyeScale*pupil/unit;
                scale=scale*kEyePupilScaleQ10[pmStyle]/1024;
            }
        } else if(n.kind==5) {
            x+=s.eyes.x+eyeVibration;y+=s.eyes.y;scale=ringScale;
            shadeIndex=static_cast<u32>(morph*15/(99*unit));paint=opxy::draw::Paint::stroke;
        } else if(n.kind==6) {
            // Palette0..4 =80,92,103,115,127; different end shade per tile.
            shadeIndex=static_cast<u32>(4-((4-s.tileShade[n.limb])*s.gate+unit/2)/unit);
            paint=opxy::draw::Paint::fill_and_stroke;
        }
        place(frame,i,x,y,scale,shadeIndex,paint);turn(frame,i,rot);
    }
    eye_intro::apply(s,frame);
    // GUI-only 0..99 captions; keep FRACTURE's SDK enum label.
    amount_caption(frame,0,input.position(0));
    header(frame,1,"");
    amount_caption(frame,2,input.position(2));
    amount_caption(frame,3,input.position(3));
}
}
