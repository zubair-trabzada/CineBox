// Copy this file to films/<your_name>/film.cpp. Change the output id below to match.
#include "cinebox.hpp"
using namespace cb;

Film film() {
    // Output id, title, frames per second, then {length in frames, lens in mm, shot name}.
    return {"starter", "First light", 24, {
        {72, 28, "Approach"},
        {48, 50, "Lift off"}
    }};
}

void draw(Scene& s, const Frame& f) {
    // f.time spans the whole film. f.u resets from 0 to 1 on each shot.
    V hero={1.4f*sinf(f.time), 1.4f+3*smooth(3,5,f.time), -2*f.time};
    if (f.shot==1) {
        V camera=mix(V{5,3,7},V{-2,1,3},f.u);
        s.lookAt(camera,hero,f.lens);
    } else {
        s.lookAt(hero+V{6,1,5},hero,f.lens);
    }
    s.clear({{.32f,.18f,-1}});
    s.ground(0,rgb(0x216b84));
    for(float side:{-1.f,1.f}) {
        for(int i=0;i<8;i++) {
            s.box({4*side,1.5f,3.f-3*i},{.42f,3,.42f},rgb(0xfde6bf));
        }
    }
    s.oval(hero,{.78f,.78f,.78f},rgb(0xff631b),16,10);
}
