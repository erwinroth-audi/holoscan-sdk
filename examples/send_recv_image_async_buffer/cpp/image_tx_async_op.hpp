/*
 * SPDX-FileCopyrightText: Copyright (c) 2025 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef IMAGE_TX_ASYNC_OP_HPP
#define IMAGE_TX_ASYNC_OP_HPP

#include <vector>
#include <string>
#include <memory>

#include <holoscan/holoscan.hpp>

// STB Image library for loading images
// Download from: https://raw.githubusercontent.com/nothings/stb/master/stb_image.h
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace holoscan::ops {

struct ImageData {
  std::vector<unsigned char> data;
  int width;
  int height;
  int channels;
};

class ImageTxAsyncOp : public Operator {
 public:
  HOLOSCAN_OPERATOR_FORWARD_ARGS(ImageTxAsyncOp)

  ImageTxAsyncOp() = default;

  void setup(OperatorSpec& spec) override {
    spec.output<std::shared_ptr<ImageData>>("out");
    spec.param(image_path_, "image_path", "Image Path", "Path to the input image file");
  }

  void start() override {
    // Load the image once during initialization
    int width, height, channels;
    unsigned char* img = stbi_load(image_path_.get().c_str(), &width, &height, &channels, 0);
    
    if (!img) {
      throw std::runtime_error("Failed to load image: " + image_path_.get());
    }

    // Store the image data
    image_data_ = std::make_shared<ImageData>();
    image_data_->width = width;
    image_data_->height = height;
    image_data_->channels = channels;
    image_data_->data.assign(img, img + (width * height * channels));
    
    stbi_image_free(img);
    
    HOLOSCAN_LOG_INFO("Loaded image: {}x{} with {} channels", width, height, channels);
  }

  void compute(InputContext& op_input, OutputContext& op_output,
               ExecutionContext& context) override {
    // Transmit the same image
    op_output.emit(image_data_, "out");
    HOLOSCAN_LOG_INFO("Transmitted image {}", count_++);
  }

 private:
  Parameter<std::string> image_path_;
  std::shared_ptr<ImageData> image_data_;
  int count_ = 1;
};

}  // namespace holoscan::ops

#endif /* IMAGE_TX_ASYNC_OP_HPP */