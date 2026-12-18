#pragma once
#include <string>
#include <cstdint>
#include <memory>
struct Video {
    virtual ~Video() = default;
    virtual void push(const uint32_t* pixels) = 0;
    virtual void finish() = 0;
};
std::unique_ptr<Video> openVideo(const std::string& path,int w,int h,int fps);
