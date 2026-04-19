#include "image_processor.h"
#include <cmath>
#include <algorithm>

void WhirlFilter::Apply(ParsedImage& image) {
    const auto& pixels = image.GetPixels();
    int h = static_cast<int>(pixels.size());
    int w = static_cast<int>(pixels[0].size());
    int center_y = h / 2;
    int center_x = w / 2;
    std::vector<std::vector<Color>> new_pixels(h, std::vector<Color>(w));
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            double dx = x - center_x;
            double dy = y - center_y;
            double r = std::sqrt(dx * dx + dy * dy);
            if (r < radius_) {
                double cur_angle = std::atan2(dy, dx);
                double angle = cur_angle + (strength_ * std::exp(-r / radius_));
                int src_x = static_cast<int>(center_x + r * std::cos(angle));
                int src_y = static_cast<int>(center_y + r * std::sin(angle));
                src_x = std::clamp(src_x, 0, static_cast<int>(w) - 1);
                src_y = std::clamp(src_y, 0, static_cast<int>(h) - 1);
                new_pixels[y][x] = pixels[src_y][src_x];
            } else {
                new_pixels[y][x] = pixels[y][x];
            }
        }
    }
    image.SetPixels(new_pixels);
}

WhirlFilter::~WhirlFilter() {
}
