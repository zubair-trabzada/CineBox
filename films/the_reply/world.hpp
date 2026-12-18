// Drifting banks of faceted clouds and distant peaks.
void landscape(Scene& s,const Frame& f){
    if(f.shot==3||f.shot==4||f.shot==5||f.shot==8)return;
    float t=f.time;
    s.ground(-28,rgb(0xe0dfdc));
    for(int i=0;i<36;i++){
        float a=i*2.4f,d=115+hash(i+22)*360;
        V p={d*cosf(a),-37,d*sinf(a)};
        float h=14+hash(i+55)*43;
        if(s.visible(p,h+18)){
            V peak=p+V{21*(hash(i+77)-.5f),h,11*(hash(i+99)-.5f)},ridge=mix(p,peak,.68f);
            s.tube(p,ridge,h*.76f,h*.25f,rgb(0x61748e),6);
            s.tube(ridge,peak,h*.25f,0,rgb(0xffebce),6);
        }
    }
    for(int j=-12;j<=12;j++)for(int i=-12;i<=12;i++){
        int id=(j+12)*25+i+12;
        float x=i*15.f+hash(id*8)*10+t*.37f;
        float z=j*15.f+hash(id*8+1)*11;
        V p={x,-26+4*hash(id*8+2),z};
        if(!s.visible(p,20))continue;
        float light=hash(id*8+3);
        auto tint=mix(rgb(0xaabdd1),rgb(0xffedd1),light*.67f);
        s.oval(p,{13+hash(id*8+4)*6,3+4*hash(id*8+5),10+hash(id*8+6)*5},tint,8,5,.38f);
        if(light>.37f)s.oval(p+V{5,1,4},{9,3+6*hash(id*8+7),8},tint,8,5,.38f);
    }
}
void lighthouse(Scene& s,float t){
    auto drum=[&](float y0,float y1,float r,float top,Color c,int n=32,float emit=0.f){
        s.tube({0,y0,0},{0,y1,0},r,top,c,n,emit);
    };
    drum(-60,-31,17,5,iron,8);
    for(int i=0;i<13;i++){
        V p=yaw({5+hash(i+89)*6,-49,0},i*2.4f);
        s.tube(p,p*.65f,4+3*hash(i),.5f,iron,6);
    }
    drum(-32,-.55f,3.7f,2.01f,white);
    drum(-14,-10,2.79f,2.56f,rgb(0xb5422b));
    drum(-6,-5.5f,2.39f,2.30f,iron);
    for(int j=0;j<4;j++){
        float y=-3.55f-4.6f*j;
        for(int k=0;k<6;k++){
            float a=k*pi/3;
            s.box(yaw({1.98f-.055f*y,y,0},a),{.22f,1.3f,.58f},iron,a);
            s.box(yaw({2.10f-.055f*y,y,0},a),{.02f,.93f,.32f},gold,a,.82f);
        }
    }
    drum(-1.14f,-.20f,2.25f,4.29f,iron);
    drum(-.22f,-.02f,4.36f,4.36f,navy);
    drum(-.02f,0,4.29f,4.29f,rgb(0x647581));
    const int posts=30;
    for(int i=0;i<posts;i++){
        float a=2*pi*i/posts,b=2*pi*(i+1)/posts;
        V p=yaw({4.15f,0,0},a),q=yaw({4.15f,0,0},b);
        s.rod(p,p+V{0,1.02f,0},.034f,iron);
        for(float y:{.51f,1.02f})
            s.rod(p+V{0,y,0},q+V{0,y,0},y>.9f?.041f:.019f,iron);
        s.rod(yaw({1.63f,.004f,0},a),p,.009f,iron,4);
        s.rod(yaw({2.20f,-1.78f,0},a),p+V{0,-.18f,0},.066f,iron);
    }
    drum(0,1.81f,1.74f,1.74f,white);
    drum(1.68f,1.89f,2.19f,2.19f,iron);
    drum(1.89f,2.03f,2.05f,2.05f,gold);
    // Fresnel lens and brass ribs.
    float flash=pulse(t-7);
    Color glass=mix(rgb(0x9d6331),rgb(0xffef9a),flash);
    for(int i=0;i<17;i++){
        float y=2.09f+.123f*i,r=1.12f+.21f*sinf(pi*i/16.f);
        drum(y,y+.112f,r,r+.065f,glass,32,.77f);
    }
    for(int i=0;i<12;i++){
        V p=yaw({1.86f,0,0},2*pi*i/12);
        s.rod(p+V{0,1.88f,0},p+V{0,4.34f,0},.055f,iron);
    }
    for(int i=0;i<3;i++){
        float a=2*pi*i/3+t*.77f;
        s.box(yaw({1.5f,3.12f,0},a),{.09f,2.13f,.19f},gold,a);
    }
    drum(4.22f,4.42f,2.17f,2.17f,iron);
    drum(4.42f,5.88f,2.16f,.27f,rgb(0xa53d26));
    drum(5.88f,6.22f,.28f,.17f,gold);
    drum(6.22f,7.5f,.045f,.045f,iron,8);
    s.oval({0,6.4f,0},{.19f,.19f,.19f},gold);

    // Signal pedestal. The handle and the keeper's palm share one animated pivot.
    s.box({3.92f,.52f,.225f},{.21f,1.04f,.27f},navy);
    s.box({3.92f,1.01f,.225f},{.43f,.14f,.34f},gold);
    s.rod({3.92f,1.07f,.10f},{3.92f,1.07f,.35f},.10f,iron,20);
    s.rod({3.92f,1.07f,.35f},{3.92f,1.07f,.37f},.045f,gold,12);
    s.rod({3.92f,1.07f,.225f},knob(t),.024f,gold,12);
    s.oval(knob(t),{.059f,.059f,.059f},rgb(0xcf482c));
    for(int i=0;i<9;i++){
        float a=-.98f+i*.245f;
        s.rod({3.92f+.08f*sinf(a),1.07f+.08f*cosf(a),.35f},
              {3.92f+.08f*sinf(a),1.07f+.08f*cosf(a),.356f},.006f,white,6);
    }
}
