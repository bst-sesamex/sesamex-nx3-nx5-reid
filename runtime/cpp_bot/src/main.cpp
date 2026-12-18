// ReID pair matching demo: embedding of two pedestrian crops -> cosine distance -> same / different.
// Usage: reid_pair -m <model.meta> -i1 <image1> -i2 <image2> [-o result.jpg] [--threshold 0.625] [-w 10] [-l 50]
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

#include <opencv2/opencv.hpp>

#include "inference_worker.h"
#include "reid_processor.h"
#include "timing.h"

static double median(std::vector<double> v) {
  if (v.empty()) return 0.0;
  std::sort(v.begin(), v.end());
  const size_t n = v.size();
  return n % 2 ? v[n / 2] : 0.5 * (v[n / 2 - 1] + v[n / 2]);
}

int main(int argc, char** argv) {
  std::string img1_path = "../../test_data/-1_c1s1_001351_04.jpg";
  std::string img2_path = "../../test_data/-1_c1s1_001376_05.jpg";
  std::string model_path = "../../model/c1200/resnet50-bot-reid-c1200/resnet50-bot-reid.meta";
  std::string output_path = "../../test_data/resnet50-bot-reid_inferresult.jpg";
  float threshold = 0.625f;  // cosine distance; <= threshold means the same person (see evaluator/README.md)
  int warmup = 10;
  int loops = 50;
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-i1" && i + 1 < argc) img1_path = argv[++i];
    else if (arg == "-i2" && i + 1 < argc) img2_path = argv[++i];
    else if (arg == "-m" && i + 1 < argc) model_path = argv[++i];
    else if (arg == "-o" && i + 1 < argc) output_path = argv[++i];
    else if (arg == "--threshold" && i + 1 < argc) threshold = std::stof(argv[++i]);
    else if (arg == "-w" && i + 1 < argc) warmup = std::max(0, std::stoi(argv[++i]));
    else if (arg == "-l" && i + 1 < argc) loops = std::max(1, std::stoi(argv[++i]));
  }

  cv::Mat img1 = cv::imread(img1_path), img2 = cv::imread(img2_path);
  if (img1.empty() || img2.empty()) {
    std::cerr << "cannot read input images" << std::endl;
    return 2;
  }
  InferenceWorker worker(model_path);
  if (!worker.valid() || worker.input_scale() <= 0.0f) {
    std::cerr << "model initialization failed: " << model_path << std::endl;
    return 4;
  }
  ReidProcessor processor;
  processor.set_input_scale(worker.input_scale());

  std::vector<uint8_t> input;
  InferenceOutput output;
  std::vector<float> f1, f2;
  std::vector<double> pre_ms, inf_ms, post_ms, total_ms;
  Timing timer;
  for (int it = 0; it < warmup + loops; ++it) {
    timer.start();
    if (!processor.prepare(img1, input)) return 3;
    const double pre = timer.elapsed_ms();
    timer.start();
    if (!worker.run(input, output)) return 5;
    const double inf = timer.elapsed_ms();
    timer.start();
    f1 = processor.decode(output.embedding.data(), output.embedding.size(), worker.output_scale());
    const double post = timer.elapsed_ms();
    if (it >= warmup) {
      pre_ms.push_back(pre);
      inf_ms.push_back(inf);
      post_ms.push_back(post);
      total_ms.push_back(pre + inf + post);
    }
  }
  processor.prepare(img2, input);
  if (!worker.run(input, output)) return 5;
  f2 = processor.decode(output.embedding.data(), output.embedding.size(), worker.output_scale());

  const float dist = ReidProcessor::cosine_distance(f1, f2);
  const bool same = dist <= threshold;

  cv::Mat a, b, canvas;
  cv::resize(img1, a, cv::Size(128, 256));
  cv::resize(img2, b, cv::Size(128, 256));
  cv::hconcat(a, b, canvas);
  cv::copyMakeBorder(canvas, canvas, 60, 0, 0, 0, cv::BORDER_CONSTANT, cv::Scalar(0, 0, 0));
  char text[96];
  std::snprintf(text, sizeof(text), "cos dist %.3f (thr %.3f)", dist, threshold);
  cv::putText(canvas, text, cv::Point(8, 22), cv::FONT_HERSHEY_SIMPLEX, 0.55, cv::Scalar(0, 255, 0), 2);
  cv::putText(canvas, same ? "SAME person" : "DIFFERENT person", cv::Point(8, 48),
              cv::FONT_HERSHEY_SIMPLEX, 0.6, same ? cv::Scalar(0, 255, 0) : cv::Scalar(0, 0, 255), 2);
  if (!cv::imwrite(output_path, canvas)) {
    std::cerr << "failed to write output image: " << output_path << std::endl;
    return 6;
  }
  std::cout << "feature_dim: " << f1.size() << std::endl;
  std::cout << "cosine_distance: " << dist << " (threshold " << threshold << ")" << std::endl;
  std::cout << "match: " << (same ? "True" : "False") << std::endl;
  const double inf = median(inf_ms);
  std::cout << "frames: " << loops << " (warmup " << warmup << ")" << std::endl;
  std::cout << "preprocess_median_ms: " << median(pre_ms) << std::endl;
  std::cout << "inference_median_ms: " << inf << " (FPS " << (inf > 0 ? 1000.0 / inf : 0) << ")" << std::endl;
  std::cout << "postprocess_median_ms: " << median(post_ms) << std::endl;
  std::cout << "total_median_ms: " << median(total_ms) << std::endl;
  std::cout << "result: " << output_path << std::endl;
  return 0;
}
