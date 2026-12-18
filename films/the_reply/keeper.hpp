void keeper(Scene& s,const Frame& f){
    float t=f.time,walk=smooth(2,4.84f,t),a=-.78f*(1-walk);
    float heading=a+1.57f*(1-smooth(4.13f,5,t));
    float gait=sinf((t-2)*2*pi*1.07f)*smooth(1.93f,2.6f,t)*(1-smooth(4.09f,4.86f,t));
    float lean=smooth(5.2f,6.62f,t)*.075f;
    V foot=yaw({DECK,0,0},a);
    V body=foot+V{0,.034f*std::abs(gait)+.008f*sinf(t*2),0};
    auto p=[&](float x,float y,float z){return body+yaw({x+lean*(y-.94f),y,z},heading);};
    // Boots, trouser legs, and articulated sleeves.
    for(float k:{-1.f,1.f}){
        float d=k*gait;
        // The supporting foot is planted while the opposite boot clears the deck.
        float phase=walk*6+(k<0?1.f:0.f);
        float cycle=fmodf(phase,2.f);
        float planted=std::floor(phase/2.f)*2+(k<0?-1.f:0.f);
        float stride=clamp((planted+2*smooth(.04f,.96f,cycle))/6.f);
        float lift=(cycle<1 && stride>0 && stride<1)?.118f*sinf(pi*cycle):0;
        V ankle=yaw({DECK,.16f+lift,0},-.78f*(1-stride))+yaw({0,0,k*.117f},heading);
        s.oval({ankle.x,.004f,ankle.z},{.248f,.002f,.144f},rgb(0x425565),12,4,.8f,heading);
        V knee=p(.06f+d*.18f,.51f+std::max(0.f,d)*.085f,k*.117f);
        s.rod(p(0,.9f,k*.115f),knee,.105f,navy);
        s.rod(knee,ankle,.087f,iron);
        s.tube(ankle-V{0,.07f,0},ankle+V{0,.19f,0},.096f,.111f,navy);
        s.box(ankle+yaw({.064f,-.083f,0},heading),{.32f,.15f,.188f},navy,heading);
        s.box(ankle+yaw({.064f,-.136f,0},heading),{.33f,.046f,.192f},rgb(0x121c2a),heading);
        V shoulder=p(0,1.38f,.245f*k);
        float reach=k>0?smooth(4.42f,5.37f,t)*(1-smooth(6.74f,7.66f,t)):0;
        V wrist=mix(p(-.25f*d,.822f,.338f*k),knob(t)+V{-.037f,.018f,.026f},reach);
        V elbow=mix(p(-.10f-.10f*d,1.113f,.32f*k),mix(shoulder,wrist,.46f)+V{0,-.125f,.073f},reach);
        s.oval(shoulder,{.128f,.14f,.132f},yellow);
        s.tube(shoulder,elbow,.13f,.102f,yellow);
        s.oval(elbow,{.105f,.105f,.105f},yellow);
        s.tube(elbow,wrist,.102f,.083f,yellow);
        s.rod(mix(wrist,elbow,.20f),wrist,.099f,iron);
        s.oval(wrist,{.091f,.075f,.06f},rgb(0x7a402a));
        if(reach>.3f)for(int i=0;i<4;i++)
            s.oval(wrist+V{.054f,.036f-.025f*i,.031f},{.052f,.016f,.031f},rgb(0x9a5737));
    }
    s.tube(p(0,.70f,0),p(0,1.38f,0),.316f,.268f,yellow,16);
    s.tube(p(0,.71f,0),p(0,.755f,0),.324f,.322f,gold,16);
    s.oval(p(0,1.355f,0),{.276f,.16f,.284f},yellow);
    s.oval(p(-.18f,1.395f,0),{.205f,.196f,.303f},gold,14,7,0,heading);
    s.rod(p(0,1.4f,0),p(0,1.55f,0),.185f,navy,16);
    s.rod(p(0,1.435f,0),p(0,1.475f,0),.19f,rgb(0xc34727),16);

    // Turn slightly toward the passing eye. A cool reflected light crosses his face.
    float turn=heading-.17f+.37f*smooth(15,20,t);
    float tilt=-.14f+.23f*smooth(11.8f,16.5f,t);
    auto head=[&](float x,float y,float z){return p(.012f,1.718f,0)+yaw(roll({x,y,z},tilt),turn);};
    float blue=smooth(16,18.3f,t)*(1-smooth(19,20.84f,t));
    auto face=mix(skin,rgb(0x77bcbd),blue*.70f);
    auto hair=mix(beard,rgb(0x83dede),blue*.64f);
    auto ball=[&](float x,float y,float z,V r,Color color){s.oval(head(x,y,z),r,color,16,10,0,turn);};
    ball(0,0,0,{.16f,.202f,.153f},face);
    ball(-.054f,-.036f,0,{.145f,.197f,.157f},hair);
    ball(.067f,-.119f,0,{.149f,.141f,.156f},hair);
    float smile=smooth(19.2f,20.46f,t);
    for(float k:{-1.f,1.f}){
        ball(-.022f,-.018f,k*.15f,{.038f,.052f,.026f},face);
        ball(.124f,.01f,k*.066f,{.032f,.019f,.028f},white);
        ball(.151f,.011f,k*.063f,{.012f,.016f,.015f},navy);
        ball(.16f,.016f,k*.064f,{.0045f,.0045f,.0045f},white);
        s.rod(head(.155f,.043f,k*.031f),head(.116f,.046f+smile*.012f,k*.11f),.012f,iron);
        for(int i=0;i<6;i++){
            auto lip=[&](float v){return head(.219f-.020f*v*v,-.107f+.023f*smile*v*v,k*.074f*v);};
            s.rod(lip(i/6.f),lip((i+1)/6.f),.0065f,navy);
        }
        ball(.171f,-.065f,k*.041f,{.039f,.021f,.057f},white);
    }
    ball(.163f,-.021f,0,{.056f,.053f,.04f},mix(face,rgb(0xb6472b),.3f));
    ball(-.028f,.119f,0,{.187f,.156f,.175f},navy);
    s.rod(head(0,.066f,0),head(0,.132f,0),.191f,iron,24);
    s.rod(head(0,.113f,0),head(0,.122f,0),.193f,gold,24);
    for(int i=0;i<28;i++){
        float ang=pi*i/14;
        s.rod(head(.19f*cosf(ang),.071f,.19f*sinf(ang)),
              head(.19f*cosf(ang),.106f,.19f*sinf(ang)),.0033f,navy,5);
    }
}
