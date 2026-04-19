#include "image_processor.h"
#include <algorithm>
#include <cmath>

MatrixFilter::MatrixFilter() {
}

void MatrixFilter::Apply(ParsedImage& image) {
    const auto& pixels = image.GetPixels();
    int h = static_cast<int>(pixels.size());
    int w = static_cast<int>(pixels[0].size());
    int k = static_cast<int>(kernel_.size()) / 2;
    std::vector<std::vector<Color>> new_pixels(h, std::vector<Color>(w));
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            Color sum(0, 0, 0);
            for (int dy = -k; dy <= k; ++dy) {
                for (int dx = -k; dx <= k; ++dx) {
                    int near_y = std::clamp(y + dy, 0, h - 1);
                    int near_x = std::clamp(x + dx, 0, w - 1);
                    double coeff = kernel_[dy + k][dx + k];
                    sum += pixels[near_y][near_x] * coeff;
                }
            }
            sum = Color(std::clamp(sum.b, 0.0, 1.0), std::clamp(sum.g, 0.0, 1.0), std::clamp(sum.r, 0.0, 1.0));
            new_pixels[y][x] = sum;
        }
    }
    image.SetPixels(new_pixels);
}

MatrixFilter::~MatrixFilter() {
}