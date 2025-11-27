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

#include <holoscan/holoscan.hpp>
#include <getopt.h>
#include <iostream>
#include "image_tx_async_op.hpp"
#include "image_rx_async_op.hpp"

class ImageAsyncBufferApp : public holoscan::Application {
 public:
  ImageAsyncBufferApp(const std::string& input_path, const std::string& output_path)
      : input_path_(input_path), output_path_(output_path) {}

  void compose() override {
    using namespace holoscan;
    
    // Create transmitter operator that sends image 100 times
    auto tx = make_operator<ops::ImageTxAsyncOp>(
        "tx", 
        make_condition<CountCondition>(100),
        Arg("image_path", input_path_));
    
    // Create receiver operator that saves the 100th image
    auto rx = make_operator<ops::ImageRxAsyncOp>(
        "rx", 
        Arg("output_path", output_path_));

    // Connect using async buffer for independent parallel execution
    add_flow(tx, rx, IOSpec::ConnectorType::kAsyncBuffer);
  }

 private:
  std::string input_path_;
  std::string output_path_;
};

void print_usage(const char* program_name) {
  std::cout << "Usage: " << program_name << " [OPTIONS]\n"
            << "Options:\n"
            << "  -i, --input PATH   Input image path (default: input.png)\n"
            << "  -o, --output PATH  Output image path (default: output.png)\n"
            << "  -h, --help         Display this help message\n";
}

int main(int argc, char** argv) {
  std::string input_path = "input.png";
  std::string output_path = "output.png";

  // Parse command line arguments
  static struct option long_options[] = {
      {"input", required_argument, 0, 'i'},
      {"output", required_argument, 0, 'o'},
      {"help", no_argument, 0, 'h'},
      {0, 0, 0, 0}
  };

  int opt;
  int option_index = 0;
  while ((opt = getopt_long(argc, argv, "i:o:h", long_options, &option_index)) != -1) {
    switch (opt) {
      case 'i':
        input_path = optarg;
        break;
      case 'o':
        output_path = optarg;
        break;
      case 'h':
        print_usage(argv[0]);
        return 0;
      default:
        print_usage(argv[0]);
        return 1;
    }
  }

  auto app = holoscan::make_application<ImageAsyncBufferApp>(input_path, output_path);

  // Create and configure the EventBasedScheduler with 2 worker threads
  auto scheduler = app->make_scheduler<holoscan::EventBasedScheduler>(
      "event-based-scheduler",
      holoscan::Arg("worker_thread_number", 2L));
  app->scheduler(scheduler);

  app->run();

  return 0;
}