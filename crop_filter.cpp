#include "image_processor.h"
#include <algorithm>

void CropFilter::Apply(ParsedImage& image) {
    const auto& pixels = image.GetPixels();
    int actual_h = std::min(static_cast<int>(pixels.size()), target_height_);
    int actual_w = std::min(static_cast<int>(pixels[0].size()), target_width_);
    std::vector<std::vector<Color>> new_pixels(actual_h, std::vector<Color>(actual_w));
    for (int i = 0; i < actual_h; ++i) {
        for (int j = 0; j < actual_w; ++j) {
            new_pixels[i][j] = pixels[pixels.size() - actual_h + i][j];
        }
    }
    image.SetPixels(new_pixels);
}

CropFilter::~CropFilter() {
}