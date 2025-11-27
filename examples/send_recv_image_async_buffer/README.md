# Send/Receive Image with Async Buffer Example

This example demonstrates the use of `IOSpec::ConnectorType::kAsyncBuffer` connectors for transmitting image data in a Holoscan application.

## Overview

There are two operators involved in this example:

1. **ImageTxAsyncOp (Transmitter)**: Loads an image from a file once during initialization and transmits the same image 100 times to its output port.

2. **ImageRxAsyncOp (Receiver)**: Receives images and saves the 100th received image to disk in PNG or JPG format.

The application is configured to use the Event-based scheduler with 2 worker threads. As the transmitter and receiver are connected with the `kAsyncBuffer` connector, they run independently in parallel in separate threads, allowing for efficient asynchronous data flow.

## Features

- **Async Buffer Communication**: Demonstrates parallel execution using async buffers
- **Image I/O**: Uses STB image libraries for loading and saving images
- **Configurable**: Supports both PNG and JPG output formats
- **Event-based Scheduling**: Efficient multi-threaded execution

## Requirements

- Input image file (default: `input.png`)
- Holoscan SDK 2.7 or later
- C++20 compiler
- **STB Image libraries** (must be downloaded separately)

## Prerequisites: Download STB Libraries

This example requires the STB image libraries, which are single-header public domain libraries. You must download them before building:

### Option 1: Download using curl or wget

```bash
cd holoscan-sdk/examples/send_recv_image_async_buffer/cpp

# Download stb_image.h
curl -O https://raw.githubusercontent.com/nothings/stb/master/stb_image.h

# Download stb_image_write.h
curl -O https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h
```

### Option 2: Download from browser

1. Download [stb_image.h](https://raw.githubusercontent.com/nothings/stb/master/stb_image.h)
2. Download [stb_image_write.h](https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h)
3. Place both files in the `holoscan-sdk/examples/send_recv_image_async_buffer/cpp/` directory

## Building

After downloading the STB libraries, build the example:

### As part of Holoscan SDK build

The example is built automatically as part of the SDK build process if the STB headers are present.

### Standalone build

```bash
mkdir build && cd build
cmake ..
make
```

## Running

### Prepare Input Image

Place an image file named `input.png` in the same directory as the executable. You can use any common image format supported by STB (PNG, JPG, BMP, TGA, etc.).

To use a different input file or output path, modify the file paths in `send_recv_image_async_buffer.cpp`:

```cpp
Arg("image_path", std::string("path/to/your/input.png"))
Arg("output_path", std::string("path/to/your/output.png"))
```

### C++ Run Instructions

* **Using deb package install or NGC container**:
  ```bash
  cd /opt/nvidia/holoscan/examples/send_recv_image_async_buffer/cpp
  ./send_recv_image_async_buffer
  ```

* **Source (dev container)**:
  ```bash
  ./run launch # optional: append `install` for install tree
  ./examples/send_recv_image_async_buffer/cpp/send_recv_image_async_buffer
  ```

* **Source (local env)**:
  ```bash
  ${BUILD_OR_INSTALL_DIR}/examples/send_recv_image_async_buffer/cpp/send_recv_image_async_buffer
  ```

## Output

The application will:
1. Load the input image once during initialization
2. Transmit the image 100 times through the async buffer
3. Save the 100th received image as `output.png` (or `output.jpg` depending on configuration)

Expected console output:
```
[info] Loaded image: 1920x1080 with 3 channels
[info] Transmitted image 1
[info] Received image 1 (1920x1080, 3 channels)
...
[info] Transmitted image 100
[info] Received image 100 (1920x1080, 3 channels)
[info] Saved 100th image to: output.png
```

## Implementation Details

### STB Image Libraries

This example uses the STB image libraries, which are single-header public domain libraries for image I/O:
- **stb_image.h**: For loading images (supports PNG, JPG, BMP, TGA, PSD, GIF, HDR, PIC, PNM)
- **stb_image_write.h**: For saving images (supports PNG, JPG, BMP, TGA, HDR)

These libraries must be downloaded separately as they are not included in the Holoscan SDK.

### Async Buffer Benefits

The async buffer connector allows the transmitter and receiver to operate at different rates without blocking each other. This is particularly useful when:
- Processing rates differ between operators
- You want to maximize throughput
- Operations can benefit from parallel execution

In this example, the transmitter and receiver run in separate threads, allowing them to work independently and efficiently.

## Customization

To customize the example:

1. **Change input/output paths**: Modify the `image_path` and `output_path` arguments in `send_recv_image_async_buffer.cpp`

2. **Change transmission count**: Modify the `CountCondition` parameter for the transmitter (currently set to 100)

3. **Adjust save trigger**: Modify the condition in `image_rx_async_op.hpp` to save at a different count

4. **Add image processing**: Extend the operators to perform transformations on the image data between transmission and reception

## Troubleshooting

- **Build error: "stb_image.h: No such file"**: Download the STB libraries as described in the Prerequisites section
- **Image not loading**: Ensure the input file path is correct and the file is a valid image format
- **Output not saving**: Check write permissions in the output directory
- **Build errors**: Ensure you're using C++20 or later and have the Holoscan SDK properly installed

## About STB Libraries

STB libraries (https://github.com/nothings/stb) are a collection of single-header public domain libraries for C/C++. They are widely used in game development and other applications requiring simple, portable image handling.

- **Author**: Sean Barrett and contributors
- **License**: Public domain (or MIT where public domain is not possible)
- **Size**: stb_image.h is ~283KB, stb_image_write.h is ~20KB