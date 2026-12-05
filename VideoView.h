#ifndef VIDEOVIEW_H
#define VIDEOVIEW_H

#include "ftxui/dom/node.hpp"
#include "ftxui/screen/screen.hpp"
#include "RawImage.h"
#include <mutex>

class VideoView : public ftxui::Node {
public:
    explicit VideoView(const RawImage& img, std::mutex& m) : image_(img), mutex_(m) {};
    
    void ComputeRequirement() override {
        requirement_.min_x = image_.length;
        requirement_.min_y = (image_.height + 1) / 2;
    }

    void Render(ftxui::Screen& screen) override{
        std::lock_guard<std::mutex> lock(mutex_);

        int length = image_.length;
        int height = (image_.height + 1) / 2;

        for(int cx = 0; cx < length ; cx++){
            for(int cy = 0; cy < height; cy++){
                Pixel top = image_.at(cx, 2*cy);
                Pixel bottom = 2*cy + 1 < image_.height ? image_.at(cx, 2*cy + 1) : Pixel{0,0,0,255};

                auto& cell = screen.PixelAt(box_.x_min + cx, box_.y_min + cy);
                cell.character = "▀";
                cell.foreground_color = ftxui::Color::RGB(top.r,top.g,top.b);
                cell.background_color = ftxui::Color::RGB(bottom.r,bottom.g,bottom.b);

            }
        }
    }

private:
    const RawImage& image_;
    std::mutex& mutex_;
};

#endif