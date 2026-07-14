#ifndef PLATE_COMMON_H
#define PLATE_COMMON_H

#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

extern const std::vector<std::string> CLASSES;
extern const std::vector<std::string> CLASS_NAMES_ZH;

cv::Scalar class_color(int class_id);

namespace PlateMerger {
    std::vector<std::string> split_utf8(const std::string& str);

    std::string merge(const std::string& npu_text, const std::string& cls_name);

    int correct_class_id(int orig_cls, const std::string& plate_text);
    std::string display_category(int cls_id, const std::string& plate_text);
    bool is_length_valid(int cls_id, const std::string& plate_text);
}

#endif // PLATE_COMMON_H
