#include "inference_worker.h"

InferenceWorker::InferenceWorker(const std::string& model_path)
    : model_(model_path, ReidProcessor::kMaxInputBytes) {}

bool InferenceWorker::valid() const { return model_.valid(); }

bool InferenceWorker::run(const std::vector<uint8_t>& input, InferenceOutput& output) {
  if (!valid() || input.size() > ReidProcessor::kMaxInputBytes) return false;
  if (!model_.set_input(input)) return false;
  if (!model_.run()) return false;
  if (!model_.copy_output(embedding_)) return false;
  output.embedding = embedding_;
  return true;
}

float InferenceWorker::input_scale() const { return model_.input_scale(); }
float InferenceWorker::output_scale() const { return model_.logits_scale(); }
