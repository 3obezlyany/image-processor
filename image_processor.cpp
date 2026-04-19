#include "image_processor.h"
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

int main(int argc, char** argv) {
    std::vector<std::string_view> args(argv + 1, argv + argc);
    if (args.size() <= 2) {
        std::cerr << "Usage: <input_path> <output_path> [filters...]\n"
                  << "Filters list:\n"
                  << "Crop filter (-crop <width> <height>)\n"
                  << "Grayscale filter (-gs)\n"
                  << "Negative filter (-neg)\n"
                  << "Whirl filter (-whirl <radius> <strength>)\n"
                  << "Sharpening filter (-sharp)\n"
                  << "Edge Detection filter (-edge <threshold>)\n"
                  << "Gaussian Blur filter (-blur <sigma>)\n"
                  << std::endl;
        return 1;
    }

    fs::path open_dir = args[0];
    fs::path save_dir = args[1];
    ParsedImage image;
    if (!image.Load(open_dir)) {
        std::cerr << "Failed to load image: " << open_dir << "\n";
        return 2;
    }

    std::vector<double> params;
    std::string used_filter;
    std::vector<std::string> filter_list = {"-crop", "-gs", "-neg", "-sharp", "-edge", "-blur", "-whirl"};

    for (auto it = args.begin() + 2; it != args.end(); ++it) {
        std::string_view filter_1 = *it;
        std::string filter = std::string(filter_1);
        std::transform(filter.begin(), filter.end(), filter.begin(), [](unsigned char c) { return std::tolower(c); });
        if (std::isdigit(filter[0]) && ((used_filter == "-crop" && params.size() >= 2) ||
                                        ((used_filter == "-edge" || used_filter == "-blur") && !params.empty()) ||
                                        (used_filter == "-gs" || used_filter == "-neg" || used_filter == "-sharp"))) {
            std::cout << "Extra arguments." << std::endl;
            continue;
        }
        if (filter == "-crop") {
            used_filter = filter;
            continue;
        } else if (used_filter == "-crop" && params.size() < 2) {
            try {
                size_t pos = 0;
                double val = std::stod(filter, &pos);
                if (pos != filter.size() || val == 0) {
                    throw std::runtime_error("Invalid value");
                }
                params.push_back(val);
                if (params.size() == 2) {
                    CropFilter(static_cast<int>(params[0]), static_cast<int>(params[1])).Apply(image);
                    params.clear();
                    used_filter.clear();
                }
            } catch (...) {
                std::cerr << "Invalid argument for filter \"" << used_filter << "\": " << filter << "\n";
                continue;
            }
        }
        if (filter == "-gs") {
            used_filter = filter;
            GrayscaleFilter grayscale_filter;
            grayscale_filter.Apply(image);
            used_filter.clear();
            continue;
        }
        if (filter == "-neg") {
            used_filter = filter;
            NegativeFilter neg_filter;
            neg_filter.Apply(image);
            used_filter.clear();
            continue;
        }
        if (filter == "-whirl") {
            used_filter = filter;
            continue;
        } else if (used_filter == "-whirl" && params.size() < 2) {
            try {
                size_t pos = 0;
                double val = std::stod(filter, &pos);
                if (pos != filter.size() || val == 0) {
                    throw std::runtime_error("Invalid value");
                }
                params.push_back(val);
                if (params.size() == 2) {
                    WhirlFilter(static_cast<int>(params[0]), static_cast<int>(params[1])).Apply(image);
                    params.clear();
                    used_filter.clear();
                }
            } catch (...) {
                std::cerr << "Invalid argument for \"" << used_filter << "\": " << filter << "\n";
                continue;
            }
        }
        if (filter == "-sharp") {
            used_filter = filter;
            SharpeningFilter sharp_filter;
            sharp_filter.Apply(image);
            used_filter.clear();
            continue;
        }
        if (filter == "-edge") {
            used_filter = filter;
            continue;
        } else if (used_filter == "-edge" && params.empty()) {
            try {
                size_t pos = 0;
                double val = std::stod(filter, &pos);
                if (pos != filter.size() || val == 0) {
                    throw std::runtime_error("Invalid value");
                }
                params.push_back(val);
                if (params.size() == 1) {
                    EdgeDetectionFilter(params[0]).Apply(image);
                    params.clear();
                    used_filter.clear();
                }
            } catch (...) {
                std::cerr << "Invalid argument for filter \"" << used_filter << "\": " << filter << "\n";
                continue;
            }
        }
        if (filter == "-blur") {
            used_filter = filter;
            continue;
        } else if (used_filter == "-blur" && params.empty()) {
            try {
                size_t pos = 0;
                double val = std::stod(filter, &pos);
                if (pos != filter.size() || val == 0) {
                    throw std::runtime_error("Invalid value");
                }
                params.push_back(val);
                if (params.size() == 1) {
                    GaussianBlurFilter(params[0]).Apply(image);
                    params.clear();
                    used_filter.clear();
                }
            } catch (...) {
                std::cerr << "Invalid argument for filter \"" << used_filter << "\": " << filter << "\n";
                continue;
            }
        }
        if (std::find(filter_list.begin(), filter_list.end(), filter) == filter_list.end() &&
            !std::isdigit(filter[0])) {
            std::cout << "Filter \"" << filter << "\" not found. Skipping." << std::endl;
            continue;
        }
    }
    if ((used_filter == "-crop" || used_filter == "-whirl") && params.size() < 2) {
        std::cerr << "Error: " << used_filter << " requires 2 parameters\n";
        return 3;
    }
    if ((used_filter == "-edge" || used_filter == "-blur") && params.empty()) {
        std::cerr << "Error: " << used_filter << " requires 1 parameter\n";
        return 3;
    }
    if (!image.Save(save_dir)) {
        std::cerr << "Failed to save image: " << save_dir << "\n";
        return 4;
    }
    std::cout << "Image processed and saved to " << save_dir << "\n";
    return 0;
}
