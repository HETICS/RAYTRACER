#include "io/jpeg_saver.h"

#include <cmath>
#include <stdexcept>
#include <vector>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

// Above 90, stb keeps full colour resolution instead of halving it.
static const int quality = 95;

static unsigned char toByte(double value) {
    return static_cast<unsigned char>(std::lround(value * 255));
}

void JpegSaver::save(const Image& image, const std::string& path) const {
    std::vector<unsigned char> bytes;
    for (unsigned int y = 0; y < image.height(); y++) {
        for (unsigned int x = 0; x < image.width(); x++) {
            Colour colour = image.pixel(x, y);
            bytes.push_back(toByte(colour.r()));
            bytes.push_back(toByte(colour.g()));
            bytes.push_back(toByte(colour.b()));
        }
    }

    int width = static_cast<int>(image.width());
    int height = static_cast<int>(image.height());
    if (stbi_write_jpg(path.c_str(), width, height, 3, bytes.data(), quality) == 0) {
        throw std::runtime_error("could not write the JPEG file " + path);
    }
}
