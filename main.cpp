#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <atomic>
#include <chrono>
#include <mutex>
#include <thread>
#include "VideoPlayer.h"
#include "VideoView.h"
#include <iostream>
#include <ftxui/dom/canvas.hpp>
#include <algorithm>
#include <cstdio>

const int ui_rows = 4;
using namespace ftxui;

struct ThreadGuard
{
    std::thread &t;
    std::atomic<bool> &flag;
    ~ThreadGuard()
    {
        flag = false;
        if (t.joinable())
        t.join();
    }
};

ftxui::Element centered(ftxui::Element inner) {
    using namespace ftxui;
    return vbox({ filler(), hbox({ filler(), inner, filler() }), filler() });
}

Element overlay_pause() {
    auto c = Canvas(40, 40);                 // în puncte, nu în celule
    c.DrawPointCircleFilled(20, 20, 18, Color::RGB(30, 30, 30));
    c.DrawPointCircle(20, 20, 18, Color::White);
    // două bare de pauză
    c.DrawBlockLine(14, 12, 14, 28, Color::White);
    c.DrawBlockLine(26, 12, 26, 28, Color::White);
    return canvas(std::move(c));
};

int main(int argc, char **argv)
{
    if (argc < 2)
    return 1;
    
    try
    {
        auto screen = ScreenInteractive::Fullscreen();
        auto term = Terminal::Size();
        
        int length = term.dimx - 2;
        int height = (term.dimy - ui_rows) * 2;
        video vid = open_video(argv[1], length, height);
        
        RawImage frame(vid.H, vid.L);
        std::mutex m;
        std::atomic<bool> running{true};
        std::atomic<long> frame_no{0};
        std::atomic<bool> paused{false};
        
        std::thread decoder([&]{
            try{
                RawImage local(vid.H,vid.L);
                const size_t bytes = size_t(vid.L) * vid.H * 4; // numarul de bytes intr-un frame
                auto start = std::chrono::steady_clock::now();
                auto period = std::chrono::duration<double>(1.0/vid.fps);
                long n = 0;
                bool was_paused = false;
                
                while( running ) {
                    if(paused){
                        was_paused = true;
                        std::this_thread::sleep_for(std::chrono::milliseconds(20));
                        continue;
                    }
                    
                    if(was_paused){
                        start = std::chrono::steady_clock::now();
                        n = 0;
                        was_paused = false;
                    }
                    
                    if( fread(local.pixels.data(),1,bytes,vid.pipe.get()) != bytes )
                    break;
                    {
                        std::lock_guard<std::mutex> lock(m);
                        frame = local;
                    }
                    
                    screen.PostEvent(Event::Custom);
                    ++n;
                    ++frame_no;
                    std::this_thread::sleep_until( start + std::chrono::duration_cast<std::chrono::steady_clock::duration>(period * n) );
                }
            } catch(...){
                running = false;
            }
        });
        ThreadGuard guard{decoder, running};
        
        auto fmt = [](double secs) {
            int s = static_cast<int>(secs);
            char buf[16];
            snprintf(buf, sizeof(buf), " %02d:%02d ", s / 60, s % 60);
            return std::string(buf);
        };
        
        auto ui = Renderer([&] {
            double progress = vid.frame_no_total > 0
            ? std::min(1.0, (double)frame_no / vid.frame_no_total) : 0.0;
            
            Element pause_icon = text("[PAUSED]") | bold | color(Color::White);
            
            Element video = window(text(" " + std::string(argv[1]) + " "),
            std::make_shared<VideoView>(frame, m));
            if (paused)
                video = dbox({ video, vbox({ filler(),hbox({ filler(), pause_icon, filler() }),filler() }) });
                
                return vbox({
                    video | flex,
                    hbox({ text(fmt(frame_no / vid.fps)), gauge(progress) | flex,
                        text(fmt(vid.frame_no_total / vid.fps)) }),
                        text(" [q] iesire  [spatiu] pauza ") | dim,
                    });
        });
                
                ui = CatchEvent(ui, [&](Event e)
                {
                    if( e == Event::Character('q')){
                        screen.Exit();
                        return true;
                    } 
                    if( e == Event::Character(' ')){
                        paused = !paused;
                        return true;
                    }
                    return false; });
                    
                    screen.Loop(ui);
                }
                catch (const std::exception &e)
                {
                    std::cerr << e.what() << "\n";
                    return 1;
                }
            }