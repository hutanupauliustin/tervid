#ifndef IMAGELOADER_H
#define IMAGELOADER_H

#include "RawImage.h"
#include <string>

RawImage load_image(const std::string& path, int max_length, int max_height);

#endif