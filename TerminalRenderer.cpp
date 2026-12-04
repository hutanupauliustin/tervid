#include "TerminalRenderer.h"
#include <iostream>
#include <cstdio>

TerminalRenderer::TerminalRenderer(std::ostream& out) : stream(out) {
    // RAII: Ascunde cursorul (\033[?25l) și curăță ecranul (\033[2J)
    stream << "\033[?25l\033[2J";
    stream.flush();
}

TerminalRenderer::~TerminalRenderer() {
    // Reset culori (\033[0m), arată cursorul (\033[?25h) și linie nouă
    stream << "\n\033[0m\033[?25h\n";
    stream.flush();
}

void TerminalRenderer::append_cursor_pos(int col, int line) {
    // Poziționare cursor ANSI: \033[linie;coloanaH (indexat de la 1)
    outputBuffer += "\033[" + std::to_string(line) + ';' + std::to_string(col) + 'H';
}

void TerminalRenderer::append_pixel_pair(const Pixel& top, const Pixel& bottom) {
    // FG = top pixel, BG = bottom pixel + caracterul '▀'
    outputBuffer += "\033[38;2;" + std::to_string(top.r) + ';' + std::to_string(top.g) + ';' + std::to_string(top.b) + 'm';
    outputBuffer += "\033[48;2;" + std::to_string(bottom.r) + ';' + std::to_string(bottom.g) + ';' + std::to_string(bottom.b) + 'm';
    
    int n = rand() % 5;
    switch(n){
    case 0: outputBuffer += "▀";
    break;
    case 1: outputBuffer += "@";
    break;
    case 2: outputBuffer += "#";
    break;
    case 3: outputBuffer += "%";
    break;
    case 4: outputBuffer += "&";
    break;
    }
}

void TerminalRenderer::append_pixel_row(const Pixel* upper, const Pixel* lower, int size ){
    
    for(int i = 0; i < size; i++)
        append_pixel_pair( upper != nullptr ? upper[i] : Pixel{0,0,0,255}, lower != nullptr ? lower[i] : Pixel{0,0,0,255});
    outputBuffer += "\033[0m\n";
}

void TerminalRenderer::render(const RawImage& current_frame) {
    
    bool full = first_frame || (current_frame - lastFrame) > image_switch_tollerance * current_frame.height * current_frame.length;
    // operator- creaza si lista de coordonate unde trebuie schimbati pixelii

    if(full){
        // change the entire screen at once 
        append_cursor_pos(1,1);
        for(int i = 0; i < current_frame.height; i+=2){
            const Pixel* upper = current_frame.pixels.data() + i * current_frame.length ; 
            const Pixel* lower = (i + 1 < current_frame.height) ? current_frame.pixels.data() + (i+1)*current_frame.length : nullptr;
            append_pixel_row(upper,lower, current_frame.length);
        }
        
    } else {
        // move only where needed with append move_cursor and append pixel
        for(int i = 0; i < static_cast<int>(RawImage::image_changes.size()); i++ ){
            int x = RawImage::image_changes[i].x;
            int y = RawImage::image_changes[i].y;
            const Pixel upper = current_frame.pixels[x + 2*y*current_frame.length];
            const Pixel lower = 2*y+1 < current_frame.height ? current_frame.pixels[x + (2*y+1)*current_frame.length] : Pixel{0,0,0,255};
            
            append_cursor_pos(x + 1, y + 1);
            append_pixel_pair(upper,lower);
            outputBuffer += "\033[0m";
        }
    }

    stream<<outputBuffer;
    stream.flush();
    outputBuffer.clear();
    lastFrame = current_frame;
    first_frame = false;
}