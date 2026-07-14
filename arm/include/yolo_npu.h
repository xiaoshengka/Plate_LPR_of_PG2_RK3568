#ifndef YOLO_NPU_H
#define YOLO_NPU_H

#include <string>
#include <vector>
#include <cstdint>
#include <array>
#include <opencv2/core.hpp>
#include "rknn_api.h"

struct DetectRect {
    int class_id = -1;
    float score = 0.f;
    std::array<float, 6> class_scores = {{0.f, 0.f, 0.f, 0.f, 0.f, 0.f}};
    std::array<int, 6> class_votes = {{0, 0, 0, 0, 0, 0}};
    int x_min = 0, y_min = 0, x_max = 0, y_max = 0;
    cv::Point2f kpts[4];
    float kpt_conf[4] = {0.f, 0.f, 0.f, 0.f};
    bool has_kpts = false;
    std::string plate_text;
};

// RKNN output tensor metadata, used for dequantization and layout calculation.
struct TensorMeta {
    int size;
    int n_elems;
    int type;
    int fmt;
    int zp;
    float scale;
    int n_dims;
    int dims[8];
};


class YoloNpu {
public:
    YoloNpu();
    ~YoloNpu();

    bool load_model(const std::string& model_path);
    bool infer(const uint8_t* rgb565_src, int src_w, int src_h, std::vector<DetectRect>& results);
    int input_size() const { return ai_img_size_; }
    int num_candidates() const { return num_candidates_; }

    static constexpr int NUM_CLASSES = 6;
    static constexpr int NUM_KEYPOINTS = 4;

private:
    bool decode_outputs(std::vector<DetectRect>& results, float scale_x, float scale_y);
    bool find_pose_outputs(int& boxes_idx, int& scores_idx, int& kpt_xy_idx, int& kpt_conf_idx);
    float read_output(int output_idx, size_t offset) const;

    rknn_context ctx_ = 0;
    float conf_thres_ = 0.50f;
    float iou_thres_  = 0.40f;
    float kpt_conf_thres_ = 0.60f;
    float min_plate_aspect_ = 1.60f;
    float max_plate_aspect_ = 8.00f;
    int min_box_width_ = 36;
    int min_box_height_ = 12;
    std::array<float, NUM_CLASSES> class_conf_thres_ = {{
        0.50f,  // blue
        0.50f,  // green_small
        0.50f,  // yellow_single
        0.50f,  // green_large
        0.50f,  // white
        0.50f   // black
    }};
    float blue_green_large_switch_margin_ = 0.00f;
    float blue_keep_thres_when_green_large_ = 0.00f;
    
    int n_output_ = 4;
    int ai_img_size_ = 640;
    int num_candidates_ = 8400;
    std::vector<TensorMeta> outputs_meta_;
    std::vector<std::vector<float>> output_values_;
    std::vector<uint8_t> ai_input_buf_; 
};

#endif
