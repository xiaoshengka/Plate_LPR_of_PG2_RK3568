#ifndef OCR_NPU_H
#define OCR_NPU_H

#include <string>
#include <vector>
#include <opencv2/opencv.hpp>
#include "rknn_api.h"

class OcrNpu {
public:
    OcrNpu();
    ~OcrNpu();

    bool load_model(const std::string& model_path);
    bool load_dict(const std::string& dict_path);
    
    // 输入裁剪出的车牌 BGR 图像，输出识别出的车牌字符串
    std::string infer(const cv::Mat& plate_crop_bgr);

private:
    rknn_context ctx_ = 0;
    std::vector<std::string> chars_dict_;
    std::vector<uint8_t> ocr_input_buf_;

    static constexpr int OCR_WIDTH = 160;
    static constexpr int OCR_HEIGHT = 48;
};

#endif