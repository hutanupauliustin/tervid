#ifndef RAWIMAGE_H
#define RAWIMAGE_H

#include <vector>
#include <cstdint>

struct Pixel {
    uint8_t r{0}, g{0}, b{0}, a{255};

    bool operator!=(const Pixel& other) const {
        return r != other.r || g != other.g || b != other.b || a != other.a;
    }
};

struct Coordinate{
    int x,y;
};

class RawImage {
public:
    int height{0};
    int length{0};
    std::vector<Pixel> pixels;

    inline static std::vector<Coordinate> image_changes;

    RawImage() = default;
    RawImage(int newHeight, int newLength) 
        : height(newHeight), length(newLength), pixels(static_cast<size_t>(newHeight) * newLength) {} 
    
    ~RawImage() = default;
    RawImage(const RawImage&) = default;
    RawImage(RawImage&&) noexcept = default;

    RawImage& operator=(const RawImage&) = default;
    RawImage& operator=(RawImage&&) noexcept = default;

    int operator-(const RawImage& right) const; // The distance between two images
    
    inline Pixel at(int x,int y) const{
        return this->pixels[x + y * this->length];
    }; 
};

#endif