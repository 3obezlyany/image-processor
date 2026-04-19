#include "image_processor.h"
#include <cmath>
#include <algorithm>
#include <vector>

void GaussianBlurFilter::Apply(ParsedImage& image) {
    auto pixels = image.GetPixels();
    int h = static_cast<int>(pixels.size());
    int w = static_cast<int>(pixels[0].size());
    int radius = static_cast<int>(std::ceil(3 * sigma_));
    int size = 2 * radius + 1;
    std::vector<double> kernel(size);
    double sum = 0;
    for (int i = -radius; i <= radius; ++i) {
        kernel[i + radius] = std::exp(-(i * i) / (2 * sigma_ * sigma_)) / (std::sqrt(2 * std::numbers::pi) * sigma_);
        sum += kernel[i + radius];
    }
    for (double& val : kernel) {
        val /= sum;
    }
    std::vector<std::vector<Color>> temp = pixels;
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            Color res(0, 0, 0);
            for (int dx = -radius; dx <= radius; ++dx) {
                int near_x = std::clamp(x + dx, 0, w - 1);
                res = res + pixels[y][near_x] * kernel[dx + radius];
            }
            temp[y][x] = res;
        }
    }
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            Color res(0, 0, 0);
            for (int dy = -radius; dy <= radius; ++dy) {
                int near_y = std::clamp(y + dy, 0, h - 1);
                res = res + temp[near_y][x] * kernel[dy + radius];
            }
            pixels[y][x] = res;
        }
    }
    image.SetPixels(pixels);
}

GaussianBlurFilter::~GaussianBlurFilter() {
}