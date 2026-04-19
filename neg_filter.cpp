#include "image_processor.h"

NegativeFilter::NegativeFilter() {
}

void NegativeFilter::Apply(ParsedImage& image) {
    const auto& pixels = image.GetPixels();
    std::vector<std::vector<Color>> new_pixels(pixels.size(), std::vector<Color>(pixels[0].size()));
    for (int y = 0; y < pixels.size(); ++y) {
        for (int x = 0; x < pixels[0].size(); ++x) {
            new_pixels[y][x] = Color(1 - pixels[y][x].b, 1 - pixels[y][x].g, 1 - pixels[y][x].r);
        }
    }
    image.SetPixels(new_pixels);
}

NegativeFilter::~NegativeFilter() {
}
