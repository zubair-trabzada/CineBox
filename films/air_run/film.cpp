// Starter scene. Copy this directory to films/my_film and run "sh cinebox my_film".
#include "cinebox.hpp"
using namespace cb;

Film film() {
    return {"air_run", "Air Run", 24, {
        {72, 26, "On the tail"}, {48, 42, "Through the gate"}, {72, 25, "Bank away"}
    }};
}

void draw(Scene& s, const Frame& f) {
    float t=f.time;
    V path={4*sinf(t*1.2f), 7+1.6f*cosf(t*1.65f), -23*t};
    float bank=.65f*sinf(t*1.2f);
    if(f.shot==1) s.lookAt(path+V{0,2,10},path+V{0,0,-6},f.lens,bank*.25f);
    if(f.shot==2) s.lookAt({15,5,-96},path,f.lens);
    if(f.shot==3) s.lookAt(path+V{-9,3-f.u*4,8+f.u*13},path+V{0,0,-3},f.lens);
    s.clear({{.26f,.22f,-1},rgb(0x156090),rgb(0xffda99),rgb(0xffe4bb),.006f});

    // Water, light glints, flat-topped sea stacks.
    s.ground(0,rgb(0x167f96));
    for(int i=0;i<460;i++){
        V p={(hash(3*i)-.5f)*105,.04f,-hash(3*i+1)*290};
        if(s.visible(p,2))s.box(p,{.5f+2*hash(3*i+2),.02f,.08f},rgb(0x9bdbcb));
    }
    for(int i=0;i<180;i++){
        float r=3+9*hash(i+712);
        V p={(i%2?1:-1)*(r+11+hash(i+371)*89),-1,10-340*hash(i+112)};
        V top=p+V{0,5+hash(i+95)*32,0};
        if(s.visible(top,32)){
            s.tube(p,top,r,r*.65f,rgb(0xb35137),7);
            s.tube(top,top+V{0,1,0},r*.67f,r*.62f,rgb(0xffb665),7);
        }
    }
    // Suspended slalom rings, centered on the flight path at one-second intervals.
    for(int i=1;i<=9;i++){
        V c={4*sinf(i*1.2f),7+1.6f*cosf(i*1.65f),-23.f*i};
        for(int j=0;j<32;j++){
            float a=j*pi/16,b=a+pi/16;
            s.rod(c+V{5*cosf(a),5*sinf(a),0},c+V{5*cosf(b),5*sinf(b),0},
                  .29f,j%8<2?rgb(0xfff5ca):rgb(0xff5c1a));
        }
    }
    // All aircraft parts share one local pose.
    auto point=[&](V local){return path+roll(local,bank);};
    Color red=rgb(0xff3818), white=rgb(0xfff2cf);
    s.tube(point({0,0,2.25f}),point({0,0,-1.3f}),.19f,.46f,red);
    s.tube(point({0,0,-1.3f}),point({0,0,-2.6f}),.46f,.035f,white);
    s.oval(point({0,.31f,-.75f}),{.33f,.3f,.72f},rgb(0x15324c));
    for(float k:{-1.f,1.f}){
        s.quad(point({0,0,-1.7f}),point({k*3.6f,.2f,.7f}),point({k*3.6f,.2f,1.2f}),point({0,0,.55f}),white);
        s.tri(point({0,0,1}),point({1.4f*k,0,2.3f}),point({0,0,2.2f}),red);
        s.tri(point({0,0,.4f}),point({k*.6f,1.25f,2.15f}),point({0,0,2.2f}),red);
    }
    s.oval(point({0,0,2.26f}),{.14f,.14f,.05f},rgb(0xffed98),10,6,1);
    s.glow(point({0,0,2.3f}),1.2f,{255,100,32},.65f);
}
