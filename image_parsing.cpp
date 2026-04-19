#include "image_processor.h"
#include <cmath>
#include <numbers>
#include <algorithm>
#include <string>
#include <filesystem>

namespace {
constexpr double MAX = 255.;
}  // namespace

namespace fs = std::filesystem;

Color Color::operator*(double n) const {
    return Color(b * n, g * n, r * n, a);
}

Color Color::operator+(const Color& c) const {
    return Color(b + c.b, g + c.g, r + c.r, a);
}

Color Color::operator+=(const Color& c) {
    b += c.b;
    g += c.g;
    r += c.r;
    return *this;
}

ParsedImage::ParsedImage() {
}

bool ParsedImage::Load(const std::string& file_name) {
    std::ifstream file(file_name, std::ios::binary);
    fs::path file_path(file_name);
    if (!file) {
        return false;
    } else if (file_path.extension() != ".bmp") {
        return false;
    }
    file.read(reinterpret_cast<char*>(&header_), sizeof(header_));
    file.read(reinterpret_cast<char*>(&info_), sizeof(info_));
    pixels_.resize(info_.height, std::vector<Color>(info_.width));
    int padding = (4 - (info_.width * 3) % 4) % 4;
    file.seekg(header_.offset_data, std::ios::beg);
    for (int i = 0; i < info_.height; ++i) {
        for (int j = 0; j < info_.width; ++j) {
            uint8_t temp_b = 0;
            uint8_t temp_g = 0;
            uint8_t temp_r = 0;
            file.read(reinterpret_cast<char*>(&temp_b), 1);
            file.read(reinterpret_cast<char*>(&temp_g), 1);
            file.read(reinterpret_cast<char*>(&temp_r), 1);
            pixels_[i][j] = Color(static_cast<double>(temp_b) / MAX, static_cast<double>(temp_g) / MAX,
                                  static_cast<double>(temp_r) / MAX);
        }
        if (padding > 0) {
            file.seekg(padding, std::ios::cur);
        }
    }
    return true;
}

bool ParsedImage::Save(const std::string& file_name) const {
    std::ofstream file(file_name, std::ios::binary);
    fs::path file_path(file_name);
    if (!file) {
        return false;
    } else if (file_path.extension() != ".bmp") {
        return false;
    }
    file.write(reinterpret_cast<const char*>(&header_), sizeof(header_));
    file.write(reinterpret_cast<const char*>(&info_), sizeof(info_));
    int padding = (4 - (info_.width * 3) % 4) % 4;
    uint8_t pad_byte = 0;
    for (int i = 0; i < info_.height; ++i) {
        for (int j = 0; j < info_.width; ++j) {
            uint8_t b = static_cast<uint8_t>(std::round(std::clamp(pixels_[i][j].b, 0.0, 1.0) * MAX));
            uint8_t g = static_cast<uint8_t>(std::round(std::clamp(pixels_[i][j].g, 0.0, 1.0) * MAX));
            uint8_t r = static_cast<uint8_t>(std::round(std::clamp(pixels_[i][j].r, 0.0, 1.0) * MAX));
            file.write(reinterpret_cast<char*>(&b), 1);
            file.write(reinterpret_cast<char*>(&g), 1);
            file.write(reinterpret_cast<char*>(&r), 1);
        }
        for (int p = 0; p < padding; ++p) {
            file.write(reinterpret_cast<char*>(&pad_byte), 1);
        }
    }
    return true;
}

const std::vector<std::vector<Color>>& ParsedImage::GetPixels() const {
    return pixels_;
}

void ParsedImage::SetPixels(const std::vector<std::vector<Color>>& new_pixels) {
    pixels_ = new_pixels;
    info_.width = static_cast<int32_t>(pixels_[0].size());
    info_.height = static_cast<int32_t>(pixels_.size());
}

Filter::Filter() {
}

Filter::~Filter() {
}