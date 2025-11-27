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

#ifndef IMAGE_RX_ASYNC_OP_HPP
#define IMAGE_RX_ASYNC_OP_HPP

#include <memory>
#include <string>

#include <holoscan/holoscan.hpp>

// STB Image Write library for saving images  
// Download from: https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "image_tx_async_op.hpp"

namespace holoscan::ops {

class ImageRxAsyncOp : public Operator {
 public:
  HOLOSCAN_OPERATOR_FORWARD_ARGS(ImageRxAsyncOp)

  ImageRxAsyncOp() = default;

  void setup(OperatorSpec& spec) override {
    spec.input<std::shared_ptr<ImageData>>("in");
    spec.param(output_path_, "output_path", "Output Path", "Path to save the final image");
  }

  void compute(InputContext& op_input, OutputContext& op_output,
               ExecutionContext& context) override {
    auto maybe_image = op_input.receive<std::shared_ptr<ImageData>>("in");
    
    if (!maybe_image) {
      HOLOSCAN_LOG_ERROR("Failed to receive image data");
      return;
    }

    auto image_data = maybe_image.value();
    count_++;
    
    HOLOSCAN_LOG_INFO("Received image {} ({}x{}, {} channels)", 
                     count_, image_data->width, image_data->height, image_data->channels);
    
    // Save the 100th image
    if (count_ == 100) {
      std::string output_file = output_path_.get();
      
      // Helper function to check if string ends with suffix
      auto ends_with = [](const std::string& str, const std::string& suffix) {
        if (str.length() < suffix.length()) return false;
        return str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0;
      };
      
      // Determine output format based on file extension
      bool success = false;
      if (ends_with(output_file, ".png") || ends_with(output_file, ".PNG")) {
        success = stbi_write_png(output_file.c_str(), 
                                image_data->width, 
                                image_data->height, 
                                image_data->channels, 
                                image_data->data.data(), 
                                image_data->width * image_data->channels);
      } else if (ends_with(output_file, ".jpg") || ends_with(output_file, ".jpeg") || 
                 ends_with(output_file, ".JPG") || ends_with(output_file, ".JPEG")) {
        success = stbi_write_jpg(output_file.c_str(), 
                                image_data->width, 
                                image_data->height, 
                                image_data->channels, 
                                image_data->data.data(), 
                                95); // Quality: 95%
      } else {
        // Default to PNG
        output_file += ".png";
        success = stbi_write_png(output_file.c_str(), 
                                image_data->width, 
                                image_data->height, 
                                image_data->channels, 
                                image_data->data.data(), 
                                image_data->width * image_data->channels);
      }
      
      if (success) {
        HOLOSCAN_LOG_INFO("Saved 100th image to: {}", output_file);
      } else {
        HOLOSCAN_LOG_ERROR("Failed to save image to: {}", output_file);
      }
    }
  }

 private:
  Parameter<std::string> output_path_;
  int count_ = 0;
};

}  // namespace holoscan::ops

#endif /* IMAGE_RX_ASYNC_OP_HPP */