#include "VideoPlayer.h"
#include <chrono>
#include <thread>
#include <cstdio>
#include <string>
#include <algorithm>
#include "err.h"

inline std::string ffprobe_command(const std::string& path){
    return  "ffprobe -v error -select_streams v:0 " "-show_entries stream=width,height,r_frame_rate,duration " "-of csv=p=0 \"" + path + "\"";
}

video open_video(const std::string& path,int length, int height){

    std::string probe =  ffprobe_command(path);
    PipePtr p(popen(probe.c_str(), "r"), pclose);
    if( !p)
        throw VideoError("Nu s-a putut citii fisierul");
    char buff[128];
    if(!fgets(buff, sizeof(buff),p.get())){
        throw VideoError("Nu s-a putut citii fisierul");
    }

    int w, h, num, den;
    double duration = 0;
    int n = sscanf(buff, "%d,%d,%d/%d,%lf", &w, &h, &num, &den,&duration);
    if ( n < 4 )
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
    
    std::string cmd = "ffmpeg -nostdin -loglevel error -i \"" + path + "\" -vf scale=" + std::to_string(L) + ":" + std::to_string(H) + " -f rawvideo -pix_fmt rgba - < /dev/null 2>/dev/null";
    
    PipePtr pipe (popen(cmd.c_str(), "r"),pclose);
    if (!pipe) throw VideoError("Nu pot porni ffmpeg");

    video vid;

    vid.pipe = std::move(pipe);
    vid.L = L;
    vid.H = H;
    vid.fps = fps;
    int frame_total = duration > 0 ? static_cast<int>(duration * fps) : 0;
    vid.frame_no_total = frame_total;

    return vid;
}