#ifndef ERR_H
#define ERR_H

#include <stdexcept>
#include <string>

class AppError : public std::runtime_error {
public:
    explicit AppError(const std::string& message) 
        : std::runtime_error("[AppError] " + message) {}
};

// 1. Erori legate de fișiere și decodare video
class VideoError : public AppError {
public:
    explicit VideoError(const std::string& message) 
        : AppError("Video Error: " + message) {}
};

// 2. Erori legate de operarea cu PixelBuffer / RawImage
class ImageError : public AppError {
public:
    explicit ImageError(const std::string& message) 
        : AppError("Image Error: " + message) {}
};

// 3. Erori legate de capabilitățile terminalului
class TerminalError : public AppError {
public:
    explicit TerminalError(const std::string& message) 
        : AppError("Terminal Error: " + message) {}
};

#endif