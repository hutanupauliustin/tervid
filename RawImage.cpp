#include "RawImage.h"
#include "err.h"

int RawImage::operator-(const RawImage& right) const {
    if (height != right.height || length != right.length) {
        throw ImageError("Imaginile comparate nu au marimi egale");
    }
    
    int diff = 0;
    image_changes.clear();
    
    for (int cy = 0; cy < (height + 1) / 2; ++cy) {
        for (int cx = 0; cx < length; ++cx) {
            size_t top = static_cast<size_t>(2 * cy) * length + cx;
            bool has_bottom = (2 * cy + 1) < height;
            bool changed = false;

            if (pixels[top] != right.pixels[top]) {
                diff++;
                changed = true;
            }
            if (has_bottom) {
                size_t bottom = top + length;
                if (pixels[bottom] != right.pixels[bottom]) {
                    diff++;
                    changed = true;
                }
            }
            if (changed)
                image_changes.push_back(Coordinate{cx, cy});
        }
    }

    return diff;
}