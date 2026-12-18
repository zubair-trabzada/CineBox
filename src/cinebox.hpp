#pragma once
// CineBox • tiny immediate-mode software renderer. Y up, units in metres.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace cb {
constexpr float pi = 3.14159265f;
inline float clamp(float a, float lo=0, float hi=1) { return std::max(lo,std::min(a,hi)); }
inline float smooth(float a, float b, float x) { float t=clamp((x-a)/(b-a)); return t*t*(3-2*t); }
template<class T> T mix(T a,T b,float t) { return a+(b-a)*t; }
struct V {
    float x=0,y=0,z=0;
    V operator-() const {return {-x,-y,-z};}
    V operator+(V b) const {return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b) const {return {x-b.x,y-b.y,z-b.z};}
    V operator*(float k) const {return {x*k,y*k,z*k};}
    V operator/(float k) const {return *this*(1/k);}
};
using Color = V;
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float length(V a){return std::sqrt(dot(a,a));}
inline V unit(V a){return a/std::max(1e-8f,length(a));}
inline V yaw(V v,float a){return {v.x*cosf(a)-v.z*sinf(a),v.y,v.x*sinf(a)+v.z*cosf(a)};}
inline V pitch(V v,float a){return {v.x,v.y*cosf(a)-v.z*sinf(a),v.z*cosf(a)+v.y*sinf(a)};}
inline V roll(V v,float a){return {v.x*cosf(a)-v.y*sinf(a),v.x*sinf(a)+v.y*cosf(a),v.z};}
inline Color rgb(uint32_t c){return {float(c>>16),float((c>>8)&255),float(c&255)};}
inline uint32_t pixel(Color c){
    return uint32_t(clamp(c.z,0,255)) | uint32_t(clamp(c.y,0,255))<<8 |
           uint32_t(clamp(c.x,0,255))<<16 | 0xff000000u;
}
// Repeatable pseudo-random value for scenery. No shared state between frames.
inline float hash(uint32_t i){i ^= i>>16; i*=0x7feb352du; i^=i>>15; i*=0x846ca68bu; i^=i>>16;return (i&65535)/65535.f;}
struct Shot { int frames; float mm; std::string name; };
struct Film { std::string id,title; int fps; std::vector<Shot> shots;
    int count() const {int n=0;for(auto& s:shots)n+=s.frames;return n;}
};
struct Frame {
    int index, shot;       // Absolute zero-based frame, one-based shot number
    float time, u, lens;   // Seconds, progress through shot [0,1], focal length (mm)
};
struct Camera {V eye,target; float mm=35,bank=0;};
struct Sky {
    V sun=unit({.94f,.15f,-.31f});
    Color zenith=rgb(0x46759c), horizon=rgb(0xffd39c), haze=rgb(0xffdfbd);
    float fog=.0032f;
};
struct Scene {
    int w,h;
    std::vector<uint32_t> pixels; // BGRA on little-endian machines
    std::vector<float> depth; // inverse depth
    Camera cam;
    Sky sky;
    V right,up,front;
    float focal=0;
    static constexpr float nearPlane=.025f;
    Scene(int width,int height): w(width),h(height),pixels(w*h),depth(w*h) {}
    void lookAt(V eye,V target,float mm,float bank=0){
        cam={eye,target,mm,bank};
        front=unit(target-eye);
        V r=unit(cross(front,std::abs(front.y)>.999f?V{0,0,1}:V{0,1,0}));
        V u=cross(r,front);
        right=r*cosf(bank)+u*sinf(bank); up=cross(right,front);
        focal=w*mm/36.f; // 36 mm wide film gate
    }
    V local(V p) const {p=p-cam.eye;return {dot(p,right),dot(p,up),dot(p,front)};}
    V project(V p) const {float iz=1/p.z;return {w*.5f+p.x*focal*iz,h*.5f-p.y*focal*iz,iz};}
    bool visible(V center,float radius) const{
        V p=local(center);
        return p.z+radius>nearPlane && std::abs(p.x)*focal<w*.5f*p.z+radius*(focal+w*.5f)
            && std::abs(p.y)*focal<h*.5f*p.z+radius*(focal+h*.5f);
    }
    void clear(Sky s={}){
        sky=s; sky.sun=unit(s.sun);
        std::fill(depth.begin(),depth.end(),0.f);
        for(int y=0;y<h;y++){
            V base=front*focal+up*(h*.5f-y-.5f);
            for(int x=0;x<w;x++){
                V d=unit(base+right*(x+.5f-w*.5f));
                float co=clamp(dot(d,sky.sun)), t=clamp(d.y*1.55f);
                float glow=co*co; glow*=glow; glow*=glow; glow*=glow;
                Color c=mix(sky.horizon,sky.zenith,std::sqrt(t));
                c=mix(c,Color{255,193,114},glow*.42f);
                c=c+Color{45,39,19}*(glow*glow*glow);
                c=mix(c,Color{255,255,222},smooth(.9985f,.99875f,co));
                pixels[y*w+x]=pixel(c);
            }
        }
    }
    // An infinite ground plane, avoiding very long triangles at the horizon.
    void ground(float level,Color c) {
        for(int y=0;y<h;y++){
            V base=front+(up*((h*.5f-y-.5f)/focal));
            for(int x=0;x<w;x++){
                V ray=base+right*((x+.5f-w*.5f)/focal);
                if(std::abs(ray.y)<1e-6f)continue;
                float dist=(level-cam.eye.y)/ray.y;
                int i=y*w+x;
                if(dist<=nearPlane||depth[i]>1/dist)continue;
                float k=dist*sky.fog, haze=k/(1+k);
                float highlight=clamp(dot(unit({ray.x,-ray.y,ray.z}),sky.sun));
                for(int j=0;j<7;j++)highlight*=highlight;
                pixels[i]=pixel(mix(c,sky.haze,haze)+Color{125,91,59}*highlight);
                depth[i]=1/dist;
            }
        }
    }
    // Rasterize a projected triangle. A constant face color keeps faceted shapes legible.
    void fill(V a,V b,V c,uint32_t col){
        float area=(b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
        if(std::abs(area)<.0001f)return;
        if(area<0){std::swap(b,c);area=-area;}
        int x0=std::max(0,int(std::floor(std::min({a.x,b.x,c.x}))));
        int x1=std::min(w-1,int(std::ceil(std::max({a.x,b.x,c.x}))));
        int y0=std::max(0,int(std::floor(std::min({a.y,b.y,c.y}))));
        int y1=std::min(h-1,int(std::ceil(std::max({a.y,b.y,c.y}))));
        if(x0>x1||y0>y1)return;
        float bx=b.x-a.x, by=b.y-a.y, cx=c.x-a.x, cy=c.y-a.y;
        float db=(b.z-a.z)/area, dc=(c.z-a.z)/area;
        for(int y=y0;y<=y1;y++){
            float v=(x0+.5f-a.x)*cy-(y+.5f-a.y)*cx;
            float t=bx*(y+.5f-a.y)-by*(x0+.5f-a.x);
            int i=y*w+x0;
            for(int x=x0;x<=x1;x++,i++,v+=cy,t-=by){
                if(v>=-.0002f && t>=-.0002f && v+t<=area+.0002f){
                    float z=a.z+db*v+dc*t;
                    if(z>depth[i]){depth[i]=z;pixels[i]=col;}
                }
            }
        }
    }
    void tri(V a,V b,V c,Color base,float emission=0){
        V A=local(a),B=local(b),C=local(c);
        if(std::max({A.z,B.z,C.z})<=nearPlane)return;
        V mid=(a+b+c)/3.f,n=unit(cross(b-a,c-a));
        if(dot(n,cam.eye-mid)<0)n=-n;
        float key=clamp(dot(n,unit(sky.sun+V{0,.54f,0})));
        float rim=1-std::abs(dot(unit(cam.eye-mid),n));
        float shade=.70f+.17f*n.y+.26f*key;
        Color lit=base*shade+Color{29,16,4}*key+Color{9,14,19}*(1-key)
                 +Color{17,12,7}*(rim*rim);
        float dist=length(cam.eye-mid);
        float fog=clamp(1-1/(1+dist*sky.fog));
        uint32_t color=pixel(mix(mix(lit,base,emission),sky.haze,fog*fog*(2-fog)));
        if(std::min({A.z,B.z,C.z})>=nearPlane){fill(project(A),project(B),project(C),color);return;}
        V in[]={A,B,C},out[4];int count=0;
        for(int i=0;i<3;i++){
            V p=in[i],q=in[(i+1)%3];
            if(p.z>=nearPlane)out[count++]=p;
            if((p.z>=nearPlane)!=(q.z>=nearPlane))
                out[count++]=mix(p,q,(nearPlane-p.z)/(q.z-p.z));
        }
        for(int i=2;i<count;i++)fill(project(out[0]),project(out[i-1]),project(out[i]),color);
    }
    void quad(V a,V b,V c,V d,Color color,float e=0){
        tri(a,b,c,color,e);tri(a,c,d,color,e);
    }
    void block(V p,V x,V y,V z,Color color,float e=0){
        V a=p-x-y-z,b=p+x-y-z,c=p+x+y-z,d=p-x+y-z;
        V f=a+z*2,g=b+z*2,h1=c+z*2,i=d+z*2;
        quad(a,b,c,d,color,e);quad(f,g,h1,i,color,e);quad(a,b,g,f,color,e);
        quad(c,d,i,h1,color,e);quad(a,d,i,f,color,e);quad(b,c,h1,g,color,e);
    }
    void box(V p,V size,Color color,float angle=0,float e=0){
        block(p,yaw({size.x/2,0,0},angle),{0,size.y/2,0},yaw({0,0,size.z/2},angle),color,e);
    }
    void tube(V a,V b,float ra,float rb,Color color,int sides=12,float e=0){
        V dir=unit(b-a);
        V x=unit(cross(dir,std::abs(dir.y)>.98f?V{0,0,1}:V{0,1,0})),y=cross(dir,x);
        V last=x;
        for(int i=1;i<=sides;i++){
            float angle=2*pi*i/sides;
            V d=x*cosf(angle)+y*sinf(angle);
            quad(a+last*ra,b+last*rb,b+d*rb,a+d*ra,color,e);
            if(ra>0)tri(a,a+d*ra,a+last*ra,color,e);
            if(rb>0)tri(b,b+d*rb,b+last*rb,color,e);
            last=d;
        }
    }
    void rod(V a,V b,float r,Color c,int sides=8,float e=0){tube(a,b,r,r,c,sides,e);}
    void oval(V center,V r,Color col,int n=12,int m=8,float emission=0,float angle=0){
        if(!visible(center,std::max({r.x,r.y,r.z})))return;
        auto point=[&](float a,float b){return center+yaw({r.x*cosf(a)*cosf(b),r.y*sinf(b),r.z*sinf(a)*cosf(b)},angle);};
        for(int j=0;j<m;j++){
            float b=pi*(float(j)/m-.5f),d=b+pi/m;
            V p=point(0,b),q=point(0,d);
            for(int i=1;i<=n;i++){
                float a=2*pi*i/n;
                V u=point(a,b),v=point(a,d);
                quad(p,u,v,q,col,emission);p=u;q=v;
            }
        }
    }
    // Additive halo, occluded by foreground geometry.
    void glow(V center,float radius,Color tint,float power){
        V p=local(center);
        if(p.z<=nearPlane||power<=0)return;
        float r=radius*focal/p.z;
        V q=project(p);
        for(int y=std::max(0,int(q.y-r));y<=std::min(h-1,int(q.y+r));y++)
        for(int x=std::max(0,int(q.x-r));x<=std::min(w-1,int(q.x+r));x++){
            int i=y*w+x;
            float f=clamp(1-((x-q.x)*(x-q.x)+(y-q.y)*(y-q.y))/(r*r));
            if(depth[i]*(p.z-.15f*radius)<=1)
                pixels[i]=pixel(rgb(pixels[i]&0xffffff)+tint*(power*f*f*f));
        }
    }
};
} // namespace cb

// Every film implements these two functions. See films/air_run for a short example.
cb::Film film();
void draw(cb::Scene& scene,const cb::Frame& frame);
