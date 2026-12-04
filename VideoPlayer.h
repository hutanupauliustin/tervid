#ifndef VIDEOPLAYER_H
#define VIDEOPLAYER_H

#include "TerminalRenderer.h"
#include <string>



void play_video(const std::string& path, TerminalRenderer& renderer, int max_length, int max_height);

#endif