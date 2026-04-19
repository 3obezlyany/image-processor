#include "image_processor.h"

namespace {
constexpr double R = 0.299;
constexpr double G = 0.587;
constexpr double B = 0.114;
}  // namespace

GrayscaleFilter::GrayscaleFilter() {
}

void GrayscaleFilter::Apply(ParsedImage& image) {
    const auto& pixels = image.GetPixels();
    std::vector<std::vector<Color>> new_pixels(pixels.size(), std::vector<Color>(pixels[0].size()));
    for (int y = 0; y < pixels.size(); ++y) {
        for (int x = 0; x < pixels[0].size(); ++x) {
            double new_cast = R * pixels[y][x].r + G * pixels[y][x].g + B * pixels[y][x].b;
            new_pixels[y][x] = Color(new_cast, new_cast, new_cast);
        }
    }
    image.SetPixels(new_pixels);
}

GrayscaleFilter::~GrayscaleFilter() {
}