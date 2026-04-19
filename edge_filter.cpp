#include "image_processor.h"
#include <algorithm>
#include <cmath>
#include <vector>

void EdgeDetectionFilter::Apply(ParsedImage& image) {
    GrayscaleFilter gray;
    gray.Apply(image);
    MatrixFilter::Apply(image);
    auto pixels = image.GetPixels();
    std::vector<std::vector<Color>> new_pixels(pixels.size(), std::vector<Color>(pixels[0].size()));
    for (int y = 0; y < pixels.size(); ++y) {
        for (int x = 0; x < pixels[0].size(); ++x) {
            double intensity = std::max({pixels[y][x].r, pixels[y][x].g, pixels[y][x].b});
            if (intensity > treshold_) {
                new_pixels[y][x] = Color(1., 1., 1.);
            } else {
                new_pixels[y][x] = Color(0., 0., 0.);
            }
        }
    }
    image.SetPixels(new_pixels);
}

EdgeDetectionFilter::~EdgeDetectionFilter() {
}
