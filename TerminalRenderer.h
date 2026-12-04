#ifndef TERMINALRENDERER_H
#define TERMINALRENDERER_H

#include "err.h"
#include "RawImage.h"
#include <string>
#include <ostream>
#include <iostream>

class TerminalRenderer{

    RawImage lastFrame;
    std::string outputBuffer;
    bool first_frame{true};
    

    constexpr static const float image_switch_tollerance = 0.5f;

    void append_cursor_pos(int col, int line);
    void append_pixel_pair(const Pixel& top, const Pixel& bottom);
    void append_pixel_row(const Pixel* upper, const Pixel* lower, int size );

    public:

    std::ostream& stream;

    explicit TerminalRenderer(std::ostream& out = std::cout);
    ~TerminalRenderer();

    void render(const RawImage& current_frame);
};

#endif