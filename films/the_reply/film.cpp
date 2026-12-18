// THE REPLY  |  A lighthouse keeper signals an old friend above the clouds.
// Edit the constants or the shot table, then run: sh cinebox the_reply --preview
#include "cinebox.hpp"
using namespace cb;

constexpr int FPS = 24;
constexpr int WHALE_REVEAL_FRAME = 288;  // zero-based, 12 seconds
constexpr float WHALE_LENGTH_METERS = 120;
constexpr float CAMERA_PULLBACK_DISTANCE = 73;
constexpr float SHOT_6_FOCAL_LENGTH = 24;
constexpr float WHALE_ASCENT_SPEED = 1.0f;

Film film() {
    return {"the_reply", "The Reply", FPS, {
        { 48, 24, "The outpost" },
        { 72, 35, "Footsteps" },
        { 48, 85, "The lever" },
        { 72, 50, "Two short, one long" },
        { 48, 85, "Waiting" },
        { 96, SHOT_6_FOCAL_LENGTH, "The breach" },
        { 72, 50, "The reply" },
        { 48, 85, "Recognition" },
        { 96, 18, "Old friends" }
    }};
}

namespace {
constexpr float DECK = 3.36f;
const Color navy=rgb(0x192d42), iron=rgb(0x294052), gold=rgb(0xe69c38), white=rgb(0xfff3d3);
const Color yellow=rgb(0xffb414), skin=rgb(0xc87950), beard=rgb(0xe3dbbf), cyan=rgb(0x38efff);

float pulse(float t) {
    auto flash=[&](float a,float b){return smooth(a,a+.08f,t)*(1-smooth(b,b+.09f,t));};
    return flash(.18f,.49f)+flash(.86f,1.17f)+flash(1.54f,2.52f);
}
float leverAngle(float t){return -.59f+1.17f*smooth(5.45f,6.65f,t);}
V knob(float t){float a=leverAngle(t);return {3.92f+.25f*sinf(a),1.07f+.25f*cosf(a),.225f};}

void camera(Scene& s,const Frame& f){
    float u=f.u,v=smooth(0,1,u);
    V eye,target;
    switch(f.shot){
    case 1: eye=mix(V{-34,4,44},V{-17,3,27},u);target={0,-3,5};break;
    case 2: {
        float a=-.78f*(1-smooth(0,.95f,u));
        eye=yaw({2.78f,.39f,2.08f},a);target=yaw({DECK,.44f,.04f},a);break;
    }
    case 3: eye={4.66f-.08f*v,1.64f,1.69f};target={3.897f,1.22f,.225f};break;
    case 4: eye=yaw({-6,3.44f,9.73f},.48f*u);target={0,3.11f,0};break;
    case 5: eye={4.88f,1.74f,1.37f-.22f*u};target={3.44f,1.71f,.015f};break;
    case 6: eye={2.19f,2.46f-.42f*v,1.336f+.04f*v};
        target=eye+V{1,-.485f+.505f*v,-.51f+.184f*v};break;
    case 7: eye={6.3f,2.6f-.6f*u,-10.7f+12.f*u};target={30,1.44f,-15.55f+20.1f*u};break;
    case 8: eye={4.90f-.16f*u,1.65f,1.055f};target={3.435f,1.714f,.018f};break;
    default: {
        float d=CAMERA_PULLBACK_DISTANCE*(1-(1-u)*(1-u));
        eye={-14-d*.91f,5+d*.23f,14+d*.24f};
        target={15,3+5*u,2+9*u};break;
    }}
    s.lookAt(eye,target,f.lens);
    s.clear({{1,.19f,.42f},rgb(0x386492),rgb(0xffcc90),rgb(0xffe3c4),.0035f});
}
#include "world.hpp"
#include "keeper.hpp"
#include "whale.hpp"
} // namespace

void draw(Scene& s,const Frame& f) {
    camera(s,f);
    landscape(s,f);
    lighthouse(s,f.time);
    keeper(s,f);
    if(f.index>=WHALE_REVEAL_FRAME)whale(s,f);
    if(f.shot==4)s.glow({0,3.14f,0},5.3f,{240,151,38},pulse(f.time-7)*1.3f);
}
