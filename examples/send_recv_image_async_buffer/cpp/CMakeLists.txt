# SPDX-FileCopyrightText: Copyright (c) 2025 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
# SPDX-License-Identifier: Apache-2.0
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# Create example executable
add_executable(send_recv_image_async_buffer
  send_recv_image_async_buffer.cpp
  image_tx_async_op.hpp
  image_rx_async_op.hpp
  stb_image.h
  stb_image_write.h
)

target_link_libraries(send_recv_image_async_buffer
  PUBLIC
  holoscan::core
)

# Install examples

# Set the install RPATH based on the location of the Holoscan SDK libraries
file(RELATIVE_PATH install_lib_relative_path ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/${HOLOSCAN_INSTALL_LIB_DIR})
set_target_properties(send_recv_image_async_buffer PROPERTIES INSTALL_RPATH "\$ORIGIN/${install_lib_relative_path}")

# Install following the relative folder path
file(RELATIVE_PATH app_relative_dest_path ${CMAKE_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

if(HOLOSCAN_INSTALL_EXAMPLE_SOURCE)
  # Install the source
  install(FILES 
    send_recv_image_async_buffer.cpp 
    image_tx_async_op.hpp 
    image_rx_async_op.hpp
    stb_image.h
    stb_image_write.h
    DESTINATION "${app_relative_dest_path}"
    COMPONENT holoscan-examples
  )

  # Install the minimal CMakeLists.txt file
  install(FILES CMakeLists.min.txt
    RENAME "CMakeLists.txt"
    DESTINATION "${app_relative_dest_path}"
    COMPONENT holoscan-examples
  )
endif()

# Install the compiled example
install(TARGETS send_recv_image_async_buffer
  DESTINATION "${app_relative_dest_path}"
  COMPONENT holoscan-examples
)

# Testing
if(HOLOSCAN_BUILD_TESTS)
  add_test(NAME EXAMPLE_CPP_SEND_RECV_IMAGE_ASYNC_BUFFER_TEST
           COMMAND send_recv_image_async_buffer
           WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
          )
  set_tests_properties(EXAMPLE_CPP_SEND_RECV_IMAGE_ASYNC_BUFFER_TEST PROPERTIES
                       PASS_REGULAR_EXPRESSION "Saved 100th image to:")
endif()