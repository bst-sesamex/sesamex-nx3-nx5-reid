#pragma once
#include <opencv2/opencv.hpp>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

// ReID (FastReID BoT-R50, Market-1501) pre/post-processing.
// Input : BGR image -> resize to 128x256 (W x H, bicubic) -> BGR->RGB -> (x - mean) / std
//         -> int8 code floor(x / input_scale + 0.5) (scale read from the model .meta) -> planar (WHD).
// Output: 2048-d embedding (INT16 * output scale); compare with cosine distance after L2 normalisation.
class ReidProcessor {
 public:
  static constexpr int kWidth = 128;
  static constexpr int kHeight = 256;
  static constexpr int kEmbedDim = 2048;
  static constexpr size_t kMaxInputBytes = static_cast<size_t>(kWidth) * kHeight * 3;

  void set_input_scale(float scale) {
    static const float kMean[3] = {123.675f, 116.28f, 103.53f};  // RGB, 0-255
    static const float kStd[3] = {58.395f, 57.12f, 57.375f};
    for (int c = 0; c < 3; ++c)
      for (int v = 0; v < 256; ++v) {
        const float x = (static_cast<float>(v) - kMean[c]) / kStd[c];
        long q = std::lround(std::floor(x / scale + 0.5f));
        q = std::min<long>(127, std::max<long>(-128, q));
        lut_[c][v] = static_cast<uint8_t>(static_cast<int8_t>(q));
      }
  }

  bool prepare(const cv::Mat& image, std::vector<uint8_t>& input) const {
    if (image.empty()) return false;
    cv::Mat resized;
    cv::resize(image, resized, cv::Size(kWidth, kHeight), 0, 0, cv::INTER_CUBIC);
    input.resize(kMaxInputBytes);
    const size_t plane = static_cast<size_t>(kWidth) * kHeight;
    uint8_t* r = input.data();
    uint8_t* g = r + plane;
    uint8_t* b = g + plane;
    for (int y = 0; y < kHeight; ++y) {
      const uint8_t* row = resized.ptr<uint8_t>(y);
      const size_t o = static_cast<size_t>(y) * kWidth;
      for (int x = 0; x < kWidth; ++x) {
        b[o + x] = lut_[2][row[3 * x + 0]];
        g[o + x] = lut_[1][row[3 * x + 1]];
        r[o + x] = lut_[0][row[3 * x + 2]];
      }
    }
    return true;
  }

  std::vector<float> decode(const int16_t* q, size_t count, float scale) const {
    const size_t n = std::min<size_t>(kEmbedDim, count);
    std::vector<float> f(n);
    for (size_t i = 0; i < n; ++i) f[i] = q[i] * scale;
    return f;
  }

  // cosine distance = 1 - cos(a, b) (equivalent to L2 distance of the L2-normalised embeddings / 2)
  static float cosine_distance(const std::vector<float>& a, const std::vector<float>& b) {
    double dot = 0, na = 0, nb = 0;
    for (size_t i = 0; i < a.size() && i < b.size(); ++i) {
      dot += a[i] * b[i];
      na += a[i] * a[i];
      nb += b[i] * b[i];
    }
    return static_cast<float>(1.0 - dot / (std::sqrt(na) * std::sqrt(nb) + 1e-12));
  }

 private:
  uint8_t lut_[3][256] = {};
};
