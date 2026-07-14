#ifndef CV_PUTTEXT_ZH_H
#define CV_PUTTEXT_ZH_H

#include <opencv2/opencv.hpp>
#include <ft2build.h>
#include FT_FREETYPE_H
#include <string>
#include <codecvt>
#include <locale>
#include <iostream>

class CvText {
    FT_Library library;
    FT_Face face;
    bool is_ready = false;
    int cur_size_ = 30;

public:
    // 构造函数：传入 TTF 字体文件，并设置字体大小
    CvText(const char* font_path, int font_size = 30) {
        if (FT_Init_FreeType(&library)) {
            std::cerr << "[ERROR] FreeType init failed!" << std::endl;
            return;
        }
        if (FT_New_Face(library, font_path, 0, &face)) {
            std::cerr << "[ERROR] Failed to load font: " << font_path << std::endl;
            return;
        }
        cur_size_ = font_size;
        FT_Set_Pixel_Sizes(face, 0, font_size);
        is_ready = true;
    }

    ~CvText() {
        if (is_ready) {
            FT_Done_Face(face);
            FT_Done_FreeType(library);
        }
    }

    bool ready() const { return is_ready; }

    // 运行时切换字体大小，方便同一个 painter 既能画大标题也能画小标签
    void setSize(int font_size) {
        if (!is_ready || font_size == cur_size_) return;
        FT_Set_Pixel_Sizes(face, 0, font_size);
        cur_size_ = font_size;
    }

    // �� OpenCV �� Mat �ϻ��������ַ���
    void putText(cv::Mat& img, const std::string& text, cv::Point pos, cv::Scalar color) {
        if (!is_ready) return;

        // �� UTF-8 std::string ת��Ϊ���ַ� std::wstring
        std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
        std::wstring wtext;
        try { wtext = converter.from_bytes(text); } 
        catch (...) { return; } // ��ֹ�Ƿ��ַ����±���

        int x = pos.x;
        int y = pos.y;

        for(wchar_t wc : wtext) {
            // ���ص�ǰ�ַ�������
            if (FT_Load_Char(face, wc, FT_LOAD_RENDER)) continue;
            FT_Bitmap& bitmap = face->glyph->bitmap;

            // �����ε����ػ�ϵ� img ͼ����
            for (unsigned int i = 0; i < bitmap.rows; ++i) {
                for (unsigned int j = 0; j < bitmap.width; ++j) {
                    unsigned char val = bitmap.buffer[i * bitmap.width + j];
                    if (val) {
                        int img_y = y - face->glyph->bitmap_top + i;
                        int img_x = x + face->glyph->bitmap_left + j;
                        
                        // �߽���
                        if (img_x >= 0 && img_y >= 0 && img_x < img.cols && img_y < img.rows) {
                            float alpha = val / 255.0f;
                            cv::Vec3b& pixel = img.at<cv::Vec3b>(img_y, img_x);
                            pixel[0] = (1 - alpha) * pixel[0] + alpha * color[0];
                            pixel[1] = (1 - alpha) * pixel[1] + alpha * color[1];
                            pixel[2] = (1 - alpha) * pixel[2] + alpha * color[2];
                        }
                    }
                }
            }
            // �����ƶ���꣬׼������һ����
            x += (face->glyph->advance.x >> 6);
        }
    }
};

#endif // CV_PUTTEXT_ZH_H