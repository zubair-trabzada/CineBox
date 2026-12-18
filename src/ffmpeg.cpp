// Windows and Linux. The encoder writes to a numeric temporary path, never shell-interpolated user input.
#include "video.hpp"
#include <cstdio>
#include <stdexcept>
#include <csignal>
#include <algorithm>
#ifdef _WIN32
#define popen _popen
#define pclose _pclose
#endif
struct Pipe : Video {
    FILE* pipe=nullptr;
    size_t count;
    Pipe(const std::string& path,int w,int h,int rate):count(size_t(w)*h){
        if(path.find_first_not_of("0123456789.abcdefghijklmnopqrstuvwxyz/-_")!=std::string::npos)
            throw std::runtime_error("Invalid temporary name");
        std::string cmd="ffmpeg -hide_banner -loglevel error -n -f rawvideo -pix_fmt bgra -s "+
            std::to_string(w)+"x"+std::to_string(h)+" -r "+std::to_string(rate)+
            " -i pipe:0 -an -c:v libx264 -preset veryfast -crf 16 -pix_fmt yuv420p -movflags +faststart "+path;
#ifdef _WIN32
        pipe=popen(cmd.c_str(),"wb");
#else
        std::signal(SIGPIPE,SIG_IGN);
        pipe=popen(cmd.c_str(),"w");
#endif
        if(!pipe)throw std::runtime_error("Cannot start FFmpeg");
    }
    void push(const uint32_t* data) override {
        if(fwrite(data,sizeof(*data),count,pipe)!=count)throw std::runtime_error("FFmpeg stopped. Check that ffmpeg with libx264 is on PATH.");
    }
    void finish() override {
        int rc=pclose(pipe);pipe=nullptr;
        if(rc)throw std::runtime_error("FFmpeg failed. Check that ffmpeg with libx264 is on PATH.");
    }
    ~Pipe(){if(pipe)pclose(pipe);}
};
std::unique_ptr<Video> openVideo(const std::string& path,int w,int h,int fps){
    return std::make_unique<Pipe>(path,w,h,fps);
}
