#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include <string>
#include <memory>
#include <cstdio>

using PipePtr = std::unique_ptr<FILE, int(*)(FILE*)>;

struct video{
    PipePtr pipe{nullptr, pclose};
    int H{0},L{0};
    double fps{0};
    int frame_no_total{0};
};

video open_video(const std::string& path, int length, int height);

#endif