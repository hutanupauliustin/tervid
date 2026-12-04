#define STB_IMAGE_IMPLEMENTATION
#include "third_party/stb_image.h"

#include "ImageLoader.h"
#include "err.h"
#include <algorithm>

RawImage load_image(const std::string& path, int max_length, int max_height) {

    int w,h,n;
    unsigned char* data = stbi_load(path.c_str(), &w, &h, &n, 4);
    if( !data )
        throw ImageError("Nu se poate incarca" + path + ":" + stbi_failure_reason());

    float scale =  std::min( static_cast<float>(max_length) / w , static_cast<float>(max_height) / h );
    int new_l = std::max(1, static_cast<int> ( w * scale));
    int new_h = std::max(1, static_cast<int>(h*scale));

    RawImage out(new_h,new_l);
    for(int y = 0; y < new_h; y++) {
        for(int x = 0; x < new_l; x++){
            int sx = x * w / new_l;
            int sy = y * h / new_h;
            const unsigned char* p = data + (static_cast<size_t>(sy) * w +sx) * 4;
            out.pixels[static_cast<size_t>(y) * new_l + x] = Pixel{p[0],p[1],p[2],p[3]};
        }
    }

    stbi_image_free(data);
    return out;
}