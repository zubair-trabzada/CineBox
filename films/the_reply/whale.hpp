// A swept body, pleated throat, flexible flukes and tapered pectoral fins.
void whale(Scene& s,const Frame& f){
    float t=f.time, age=t-float(WHALE_REVEAL_FRAME)/FPS;
    float scale=WHALE_LENGTH_METERS/120;
    float ascent=age*WHALE_ASCENT_SPEED;
    V nose={40+2*sinf(age*.49f),-25.4f+27.4f*(1-std::pow(1-clamp(ascent/4),2.f))
            +14*smooth(6,13,age),-21+6.7f*age+7*(1-smooth(0,3.82f,age))};
    auto spine=[&](float u){
        float wave=std::sin(age*1.5f-u*6)*u*u*7;
        float delay=7*u*(1-smooth(2,6,age));
        return nose+V{1.9f*sinf(u*4+age)*u, wave-delay-6*u*smooth(7,12,age),-105*u}*scale;
    };
    auto radius=[](float u){
        return 1.05f+10.25f*std::sqrt(clamp(1-std::pow((u-.21f)/(u<.21f?.21f:.91f),2.f)))
                     *(1-smooth(.28f,1,u)*.88f);
    };
    auto surface=[&](float u,float a,float lift=0.f){
        float r=radius(u)+lift;
        return spine(u)+V{-cosf(a)*r,sinf(a)*r*.90f,0}*scale;
    };
    Color back=rgb(0x153d68),belly=rgb(0x70adc2);
    for(int i=0;i<54;i++){
        float u=i/54.f,v=(i+1)/54.f;
        for(int j=0;j<32;j++){
            float a=j*pi/16,b=(j+1)*pi/16;
            float c=sinf((a+b)*.5f);
            auto color=c<-.38f?belly:mix(back,rgb(0x255581),clamp(c));
            if(c<-.38f && i<27 && j%2==0)color=color*.88f;
            s.quad(surface(u,a),surface(u,b),surface(v,b),surface(v,a),color);
            if(!i)s.tri(nose,surface(0,a),surface(0,b),back);
        }
    }
    for(float k:{-1.f,1.f}){
        auto fin=[&](float u,float side,float lift){return spine(u)+V{side*k*scale,lift*scale,0};};
        float wing=6*sinf(age*.92f);
        V root=fin(.265f,7,-2),edge=fin(.397f,19,-7+wing*.4f);
        V tip=fin(.61f,32,-10+wing),rear=fin(.47f,17,-9+wing*.4f);
        s.tri(root,edge,rear,back);
        s.tri(edge,tip,rear,rgb(0x245376));
        s.tri(rear,root,fin(.38f,8,-3),back);
        V tail=spine(1),peak=tail+V{23*k,3+6*k, -14}*scale;
        V curve=tail+V{13*k,1+3*k,-2}*scale;
        V notch=tail+V{0,-1,-8}*scale;
        s.tri(fin(.91f,0,0),curve,tail,back);
        s.tri(curve,tail,notch,back);
        s.tri(notch,curve,peak,rgb(0x215579));
    }
    s.tri(spine(.52f)+V{0,6,0}*scale,spine(.66f)+V{0,11,0}*scale,spine(.71f)+V{0,3,0}*scale,back);
    for(int i=0;i<19;i++){
        float u=.006f+.009f*i;
        s.rod(surface(u,-.39f+.22f*u,.10f),surface(u+.009f,-.39f+.22f*(u+.009f),.10f),.105f*scale,navy,6);
    }
    V eye=surface(.156f,-.075f,.12f);
    auto iris=[&](float x,float y,float z,V radius,Color c,float emit=0){
        s.oval(eye+V{x,y,z}*scale,radius*scale,c,24,14,emit);
    };
    iris(0,0,0,{.72f,1.21f,1.65f},navy);
    iris(-.39f,0,0,{.50f,.94f,1.07f},gold,.45f);
    iris(-.68f,0,0,{.35f,.81f,.82f},rgb(0x061932),.88f);
    iris(-.994f,.28f,.15f,{.065f,.17f,.19f},white,1);
    iris(-1.01f,.07f,.39f,{.042f,.069f,.07f},white,1);
    float reply=pulse(t-16);
    for(int k=0;k<3;k++){
        float u=.198f+.026f*k;
        for(int j=0;j<6;j++){
            float a=-.225f+.076f*j;
            auto point=[&](float angle){return surface(u-.026f*angle,angle,.12f);};
            Color light=mix(rgb(0x28688b),cyan,reply);
            s.rod(point(a),point(a+.078f),.31f*scale,light,8,.96f);
        }
        s.glow(surface(u,0,.6f),5*scale,cyan,reply*.57f);
    }
    for(int i=0;i<65;i++){
        float u=.26f+.57f*hash(123+i);
        V p=surface(u,hash(i+87)*.74f-.34f,.045f);
        float r=(.07f+hash(i+72)*.17f)*scale;
        s.oval(p,{r,r,r*2},rgb(0x73cad9),5,3,.55f);
    }
}
