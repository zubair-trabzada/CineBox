#include "cinebox.hpp"
#include "video.hpp"
#include <chrono>
#include <filesystem>
#include <future>
#include <fstream>
#include <iostream>
#include <sstream>
#include <thread>
#include <stdexcept>
#include <iomanip>

namespace fs=std::filesystem;
using namespace cb;
using namespace std;
namespace {
void usage(){
    cout<<"CineBox  /  local 3D camera blocking\n"
        <<"  ./cinebox [film] [--shot N] [--lens MM] [--preview | --full]\n"
        <<"  --list       List shots and frame ranges (inclusive)\n"
        <<"  --shot N     Only this shot, numbered from 1\n"
        <<"  --frame N    Save one absolute frame as a BMP, numbered from 0\n"
        <<"  --lens MM    Override the focal length (5–300 mm)\n"
        <<"  --preview    Fast 640x360 render (default is 1280x720)\n"
        <<"  --full       1920x1080 delivery render\n"
        <<"  --out PATH   Destination .mp4 or .bmp, relative to project root\n";
}
int integer(string s){
    if(s.empty()||s.find_first_not_of("0123456789")!=string::npos)throw invalid_argument("Expected a whole number, got "+s);
    return stoi(s);
}
void bmp(const Scene& s,const fs::path& path){
    ofstream out(path,ios::binary);out.exceptions(ios::failbit|ios::badbit);
    auto word=[&](uint32_t x,int n=4){for(int i=0;i<n;i++)out.put(char(x>>(8*i)));};
    out.write("BM",2);word(54+s.w*s.h*4);word(0);word(54);word(40);word(s.w);word(s.h);
    word(1,2);word(32,2);word(0);word(s.w*s.h*4);word(2835);word(2835);word(0);word(0);
    for(int j=s.h-1;j>=0;j--)out.write(reinterpret_cast<const char*>(s.pixels.data()+j*s.w),4*s.w);
    out.close();
}
int run(int argc,char** argv){
    auto f=film();
    int shot=0,lens=0,still=-1,width=1280;
    bool list=false;
    fs::path out;
    for(int i=1;i<argc;i++){
        string arg=argv[i];
        auto next=[&]()->string{if(++i>=argc)throw invalid_argument("Missing value after "+arg);return argv[i];};
        if(arg=="--help"||arg=="-h"){usage();return 0;}
        else if(arg=="--list")list=true;
        else if(arg=="--shot"){shot=integer(next());if(!shot||shot>int(f.shots.size()))throw invalid_argument("Shot is outside this film");}
        else if(arg=="--frame")still=integer(next());
        else if(arg=="--out")out=next();
        else if(arg=="--lens"){lens=integer(next());if(lens<5||lens>300)throw invalid_argument("Lens must be 5–300 mm");}
        else if(arg=="--preview")width=640;
        else if(arg=="--full")width=1920;
        else throw invalid_argument("Unknown option "+arg+". Try --help.");
    }
    if(f.fps<=0||f.shots.empty())throw invalid_argument("A film needs shots and a positive frame rate");
    int cursor=0,start=0,end=f.count();
    vector<Frame> frames;
    cout<<"CineBox  /  "<<f.title<<"  /  "<<f.count()<<" frames at "<<f.fps<<" fps\n";
    for(size_t i=0;i<f.shots.size();i++){
        auto& s=f.shots[i];
        if(s.frames<=0||s.mm<=0)throw invalid_argument("Shot duration and lens must be positive");
        if(shot==int(i+1)){start=cursor;end=cursor+s.frames;}
        if(list)cout<<setw(2)<<i+1<<"   "<<setw(4)<<cursor<<"–"<<setw(4)<<cursor+s.frames-1
                     <<"   "<<setw(3)<<(lens?lens:s.mm)<<" mm   "<<s.name<<'\n';
        for(int k=0;k<s.frames;k++)frames.push_back({cursor+k,int(i)+1,float(cursor+k)/f.fps,
            float(k)/max(1,s.frames-1),lens?float(lens):s.mm});
        cursor+=s.frames;
    }
    if(list)return 0;
    if(still>=0&&(still<start||still>=end))throw invalid_argument("Frame is outside the selected range");
    int height=width*9/16;
    string suffix=shot?"-shot"+to_string(shot):"";
    if(lens)suffix+="-"+to_string(lens)+"mm";
    if(still>=0)suffix+="-f"+to_string(still);
    if(width==640)suffix+="-preview";
    if(width==1920)suffix+="-1080p";
    string ext=still<0?".mp4":".bmp";
    if(out.empty())out=fs::path("renders")/(f.id+suffix+ext);
    if(out.extension()!=ext)throw invalid_argument("Output must end in "+ext);
    if(out.has_parent_path())fs::create_directories(out.parent_path());
    if(still>=0){Scene s(width,height);draw(s,frames[still]);bmp(s,out);cout<<"Saved "<<out.string()<<'\n';return 0;}
    fs::create_directories("renders");
    auto now=chrono::steady_clock::now();
    string tmp="renders/.cinebox-"+to_string(now.time_since_epoch().count())+".mp4";
    try{
        std::unique_ptr<Video> video;
        try {video=openVideo(tmp,width,height,f.fps);}
        catch (const std::exception& err) {
            std::error_code ec;fs::remove(tmp,ec);
            std::cerr<<"CineBox: "<<err.what()<<'\n';return 3;
        }
        int jobs=min(end-start,min(6,max(1,int(thread::hardware_concurrency()))));
        vector<unique_ptr<Scene>> scenes;
        vector<future<void>> queue(jobs);
        auto enqueue=[&](int i,int slot){
            queue[slot]=async(launch::async,[&,i,slot]{draw(*scenes[slot],frames[i]);});
        };
        scenes.reserve(jobs);
        for(int k=0;k<jobs;k++)scenes.push_back(make_unique<Scene>(width,height));
        for(int k=0;k<jobs;k++)enqueue(start+k,k);
        for(int i=start;i<end;i++){
            int k=(i-start)%jobs;
            queue[k].get();
            video->push(scenes[k]->pixels.data());
            if(i+jobs<end)enqueue(i+jobs,k);
            if((i-start)%f.fps==0||i==end-1)cout<<"\r"<<width<<"x"<<height<<"   "<<i-start+1<<"/"<<end-start
                <<"  "<<f.shots[frames[i].shot-1].name<<"          "<<flush;
        }
        video->finish();video.reset();
        fs::rename(tmp,out);
    }catch(...){std::error_code ec;fs::remove(tmp,ec);throw;}
    cout<<"\nSaved "<<out.string()<<"  ("<<fixed<<setprecision(1)
        <<chrono::duration<double>(chrono::steady_clock::now()-now).count()<<"s)\n";
    return 0;
}
}
int main(int argc,char** argv){
    try{return run(argc,argv);}catch(const exception& e){cerr<<"CineBox: "<<e.what()<<'\n';return 1;}
}
