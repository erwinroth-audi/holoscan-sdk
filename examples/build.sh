export src_dir="/ws_new/holoscan-sdk-dev/examples/ping_simple" # Add "<example_of_your_choice>/cpp" to build a specific example
export build_dir="/ws_new/holoscan-sdk-dev/examples/build" # Or the path of your choice
cmake -S $src_dir -B $build_dir -D Holoscan_ROOT="/opt/nvidia/holoscan"
cmake --build $build_dir -j