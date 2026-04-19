#pragma once

#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <cstdio>

namespace {
constexpr double FIVE = 5.;
constexpr double FOUR = 4.;
constexpr uint16_t BASESGN = 0x4D42;
constexpr uint16_t BASEBIT = 24;
}  // namespace

#pragma pack(push, 1)
struct BMPFileHeader {
    uint16_t file_type{BASESGN};
    uint32_t file_size{0};
    uint16_t reserved1{0};
    uint16_t reserved2{0};
    uint32_t offset_data{0};
};

struct BMPInfoHeader {
    uint32_t size{0};
    int32_t width{0};
    int32_t height{0};
    uint16_t planes{1};
    uint16_t bit_count{BASEBIT};
    uint32_t compression{0};
    uint32_t size_image{0};
    int32_t x_pixels_per_meter{0};
    int32_t y_pixels_per_meter{0};
    uint32_t colors_used{0};
    uint32_t colors_important{0};
};
#pragma pack(pop)

class Color {
public:
    double b, g, r, a;
    explicit Color(double b = 0., double g = 0., double r = 0., double a = 1.) : b(b), g(g), r(r), a(a){};
    Color operator*(double n) const;
    Color operator+(const Color& c) const;
    Color operator+=(const Color& c);
};

class ParsedImage {
public:
    ParsedImage();
    bool Load(const std::string& file_name);
    bool Save(const std::string& file_name) const;
    const std::vector<std::vector<Color>>& GetPixels() const;
    void SetPixels(const std::vector<std::vector<Color>>& new_pixels);

private:
    BMPFileHeader header_;
    BMPInfoHeader info_;
    std::vector<std::vector<Color>> pixels_;
};

class Filter {
public:
    Filter();
    virtual void Apply(ParsedImage& image) = 0;
    ~Filter();
};

class CropFilter : public Filter {
public:
    CropFilter(int w, int h) : target_width_(w), target_height_(h) {
    }
    void Apply(ParsedImage& image) override;
    ~CropFilter();

private:
    int target_width_{0};
    int target_height_{0};
};

class GrayscaleFilter : public Filter {
public:
    GrayscaleFilter();
    void Apply(ParsedImage& image) override;
    ~GrayscaleFilter();
};

class NegativeFilter : public Filter {
public:
    NegativeFilter();
    void Apply(ParsedImage& image) override;
    ~NegativeFilter();
};

class WhirlFilter : public Filter {
public:
    WhirlFilter(double radius, double strength) : radius_(radius), strength_(strength){};
    void Apply(ParsedImage& image) override;
    ~WhirlFilter();

private:
    double radius_{1.};
    double strength_{0.};
};

class MatrixFilter : public Filter {
public:
    MatrixFilter();
    void Apply(ParsedImage& image) override;
    ~MatrixFilter();

protected:
    std::vector<std::vector<double>> kernel_;
};

class SharpeningFilter : public MatrixFilter {
public:
    SharpeningFilter() {
        kernel_ = {{0., -1., 0.}, {-1., FIVE, -1.}, {0., -1., 0.}};
    }
};

class EdgeDetectionFilter : public MatrixFilter {
public:
    explicit EdgeDetectionFilter(double t) : treshold_(t) {
        kernel_ = {{0., -1., 0.}, {-1., FOUR, -1.}, {0., -1., 0.}};
    }
    void Apply(ParsedImage& image) override;
    ~EdgeDetectionFilter();

private:
    double treshold_{0.};
};

class GaussianBlurFilter : public MatrixFilter {
public:
    explicit GaussianBlurFilter(double s) : sigma_{s} {};
    void Apply(ParsedImage& image) override;
    ~GaussianBlurFilter();

private:
    double sigma_{0.};
};