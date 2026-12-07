#include <catch2/catch_test_macros.hpp>

#include <cstdlib>
#include <stdexcept>

#include "colour/colour.h"
#include "image/image.h"
#include "io/jpeg_saver.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// JPEG is lossy, so each channel may come back a little off.
static const int jpegTolerance = 8;

static void requirePixelNear(const unsigned char* pixels, int width, int x, int y, int r, int g, int b) {
    const unsigned char* pixel = pixels + 3 * (y * width + x);
    REQUIRE(std::abs(pixel[0] - r) <= jpegTolerance);
    REQUIRE(std::abs(pixel[1] - g) <= jpegTolerance);
    REQUIRE(std::abs(pixel[2] - b) <= jpegTolerance);
}

// Two halves of 8 rows, so each 8 x 8 JPEG block holds a single colour.
TEST_CASE("a JPEG file holds the image's size and colours, from the top left", "[jpeg]") {
    Image image(16, 16);
    for (unsigned int y = 0; y < 8; y++) {
        for (unsigned int x = 0; x < 16; x++) {
            image.setPixel(x, y, Colour(1, 0.5, 0));
        }
    }

    JpegSaver saver;
    saver.save(image, "jpeg_saver_test.jpg");

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* pixels = stbi_load("jpeg_saver_test.jpg", &width, &height, &channels, 3);

    REQUIRE(pixels != nullptr);
    REQUIRE(width == 16);
    REQUIRE(height == 16);
    requirePixelNear(pixels, width, 0, 0, 255, 128, 0);
    requirePixelNear(pixels, width, 15, 7, 255, 128, 0);
    requirePixelNear(pixels, width, 0, 8, 0, 0, 0);
    requirePixelNear(pixels, width, 15, 15, 0, 0, 0);
    stbi_image_free(pixels);
}

TEST_CASE("saving to a folder that does not exist throws", "[jpeg]") {
    JpegSaver saver;

    REQUIRE_THROWS_AS(saver.save(Image(1, 1), "no/such/folder/image.jpg"), std::runtime_error);
}
