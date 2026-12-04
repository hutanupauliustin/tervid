#include "VideoPlayer.h"
#include <chrono>
#include <thread>
#include <cstdio>
#include <string>
#include <algorithm>
#include "err.h"

inline std::string ffprobe_command(const std::string& path){
    return  "ffprobe -v error -select_streams v:0 " "-show_entries stream=width,height,r_frame_rate " "-of csv=p=0 \"" + path + "\"";
}


struct video{
    FILE* pipe{nullptr};
    int H{0},L{0};
    double fps{0};
};

video open_video(const std::string& path,int length, int height){

    std::string probe =  ffprobe_command(path);
    FILE* p = popen(probe.c_str(), "r");
    if( p == nullptr)
        throw VideoError("Nu s-a putut citii fisierul");
    char buff[128];
    if(!fgets(buff, sizeof(buff),p)){
        pclose(p);
        throw VideoError("Nu s-a putut citii fisierul");
    }
    
    pclose(p);

    int w, h, num, den;
    if (sscanf(buff, "%d,%d,%d/%d", &w, &h, &num, &den) != 4)
        throw VideoError("Nu pot citi informatiile videoului");

    if( w <= 0 || h <= 0 || den <= 0 || num <= 0)
        throw VideoError("Informatiile videoului sunt eronate");
    double fps = static_cast<double>(num) / den;

    double scale =  std::min( double(length)/w, double(height)/h);
    int L =  std::max(static_cast<int>(w * scale),2);
    int H =  static_cast<int>(h * scale);
    H -= H%2;       //ne asiguram ca este par 
    if(H < 2) H = 2;

    if( L > length || H > height)
        throw VideoError("Terminalul este prea mic");
    
    

    std::string cmd = "ffmpeg -loglevel error -i \"" + path +"\" -vf scale=" + std::to_string(L) + ":" + std::to_string(H) +" -f rawvideo -pix_fmt rgba -";
    
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) throw VideoError("Nu pot porni ffmpeg");

    video vid;

    vid.pipe = pipe;
    vid.L = L;
    vid.H = H;
    vid.fps = fps;

    return vid;
}

void play_video(const std::string& path, TerminalRenderer& renderer, int max_length, int max_height){

    video vid = open_video(path, max_length, max_height);
    RawImage frame(vid.H, vid.L);
    
    const size_t bytes = static_cast<size_t>(vid.L) * vid.H * 4;
    auto start = std::chrono::steady_clock::now();
    auto period = std::chrono::duration<double>(1.0 / vid.fps);
    long n = 0;

    while (fread(frame.pixels.data(), 1, bytes, vid.pipe) == bytes) {
        try{renderer.render(frame);}
        catch(...){pclose(vid.pipe); throw;}
        n++;
        std::this_thread::sleep_until(start + std::chrono::duration_cast<std::chrono::steady_clock::duration>(period * n));
    }
    pclose(vid.pipe);

}
