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
#include "image_tx_async_op.hpp"
#include "image_rx_async_op.hpp"

class ImageAsyncBufferApp : public holoscan::Application {
 public:
  void compose() override {
    using namespace holoscan;
    
    // Create transmitter operator that sends image 100 times
    auto tx = make_operator<ops::ImageTxAsyncOp>(
        "tx", 
        make_condition<CountCondition>(100),
        Arg("image_path", std::string("input.png")));
    
    // Create receiver operator that saves the 100th image
    auto rx = make_operator<ops::ImageRxAsyncOp>(
        "rx", 
        Arg("output_path", std::string("output.png")));

    // Connect using async buffer for independent parallel execution
    add_flow(tx, rx, IOSpec::ConnectorType::kAsyncBuffer);
  }
};

int main(int argc, char** argv) {
  auto app = holoscan::make_application<ImageAsyncBufferApp>();

  // Create and configure the EventBasedScheduler with 2 worker threads
  auto scheduler = app->make_scheduler<holoscan::EventBasedScheduler>(
      "event-based-scheduler",
      holoscan::Arg("worker_thread_number", 2L));
  app->scheduler(scheduler);

  app->run();

  return 0;
}