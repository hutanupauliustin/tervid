#include "TerminalRenderer.h"
#include "VideoPlayer.h"
#include "err.h"
#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Utilizare: " << argv[0] << " video.mp4\n";
        return 1;
    }

    // Dimensiunea terminalului
    winsize ws{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) != 0 || ws.ws_col == 0 || ws.ws_row < 2) {
        std::cerr << "Nu pot afla dimensiunea terminalului\n";
        return 1;
    }

    const int max_length = ws.ws_col;
    const int max_height = (ws.ws_row - 1) * 2;   // 2 pixeli per rând, un rând liber

    try {
        TerminalRenderer renderer;
        play_video(argv[1], renderer, max_length, max_height);
    } catch (const AppError& e) {
        // renderer-ul e deja distrus aici (ieșit din try), deci terminalul e resetat
        std::cerr << e.what() << "\n";
        return 1;
    }

    return 0;
}