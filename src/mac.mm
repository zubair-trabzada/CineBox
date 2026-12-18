// Native H.264 writer. No package manager, FFmpeg or Xcode app required.
#import <AVFoundation/AVFoundation.h>
#include "video.hpp"
#include <thread>
#include <stdexcept>
#include <cstring>

struct AppleVideo : Video {
    AVAssetWriter *writer;
    AVAssetWriterInput *input;
    AVAssetWriterInputPixelBufferAdaptor *adapter;
    int w,h,fps,index=0;
    void fail(const char* why) {
        auto reason=writer.error.localizedDescription;
        auto detail=writer.error.localizedFailureReason;
        throw std::runtime_error(std::string(why)+(reason?" — "+std::string(reason.UTF8String):"")+
            (detail?" "+std::string(detail.UTF8String):""));
    }
    AppleVideo(const std::string& filename,int W,int H,int rate):w(W),h(H),fps(rate){
        @autoreleasepool {
            NSError *err=nil;
            NSURL* file=[NSURL fileURLWithPath:[NSString stringWithUTF8String:filename.c_str()]];
            writer=[[AVAssetWriter alloc] initWithURL:file fileType:AVFileTypeMPEG4 error:&err];
            if(!writer) throw std::runtime_error(err.localizedDescription.UTF8String);
            NSDictionary* settings=@{AVVideoCodecKey:AVVideoCodecTypeH264,AVVideoWidthKey:@(w),
                AVVideoHeightKey:@(h),AVVideoCompressionPropertiesKey:@{
                    AVVideoAverageBitRateKey:@(w*h*4), AVVideoMaxKeyFrameIntervalKey:@(fps),
                    AVVideoAllowFrameReorderingKey:@NO}};
            input=[AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeVideo outputSettings:settings];
            NSDictionary* attrs=@{(id)kCVPixelBufferPixelFormatTypeKey:@(kCVPixelFormatType_32BGRA),
                (id)kCVPixelBufferWidthKey:@(w),(id)kCVPixelBufferHeightKey:@(h)};
            adapter=[AVAssetWriterInputPixelBufferAdaptor assetWriterInputPixelBufferAdaptorWithAssetWriterInput:input sourcePixelBufferAttributes:attrs];
            if(![writer canAddInput:input])fail("H.264 encoder unavailable");
            [writer addInput:input];
            if(![writer startWriting])fail("Cannot start video");
            [writer startSessionAtSourceTime:kCMTimeZero];
        }
    }
    void push(const uint32_t* pixels) override {
        @autoreleasepool {
            for(int wait=0;!input.readyForMoreMediaData;wait++){
                if(writer.status!=AVAssetWriterStatusWriting||wait>30000)fail("Video encoder stalled");
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            CVPixelBufferRef buffer=nullptr;
            if(!adapter.pixelBufferPool||CVPixelBufferPoolCreatePixelBuffer(nullptr,adapter.pixelBufferPool,&buffer)!=kCVReturnSuccess)
                fail("Cannot allocate a video frame");
            CVPixelBufferLockBaseAddress(buffer,0);
            auto dst=static_cast<unsigned char*>(CVPixelBufferGetBaseAddress(buffer));
            size_t stride=CVPixelBufferGetBytesPerRow(buffer);
            for(int row=0;row<h;row++)std::memcpy(dst+stride*row,pixels+row*w,w*4);
            CVPixelBufferUnlockBaseAddress(buffer,0);
            bool ok=[adapter appendPixelBuffer:buffer withPresentationTime:CMTimeMake(index++,fps)];
            CVPixelBufferRelease(buffer);
            if(!ok)fail("Could not write a video frame");
        }
    }
    void finish() override {
        [writer endSessionAtSourceTime:CMTimeMake(index,fps)];
        [input markAsFinished];
        dispatch_semaphore_t done=dispatch_semaphore_create(0);
        [writer finishWritingWithCompletionHandler:^{dispatch_semaphore_signal(done);}];
        dispatch_semaphore_wait(done,DISPATCH_TIME_FOREVER);
        if(writer.status!=AVAssetWriterStatusCompleted)fail("Cannot finish video");
    }
};
std::unique_ptr<Video> openVideo(const std::string& path,int w,int h,int fps){
    return std::make_unique<AppleVideo>(path,w,h,fps);
}
