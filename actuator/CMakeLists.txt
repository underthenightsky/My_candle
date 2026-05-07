# Set the C++ standard to 20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
cmake_minimum_required(VERSION 3.15)

project(myCandleProject)
# add_subdirectory(source_dir binary_dir)
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../CANdle-SDK" "${CMAKE_CURRENT_BINARY_DIR}/candle_sdk/build")

# add_subdirectory(source_dir binary_dir)
# add_subdirectory("${CMAKE_SOURCE_DIR}/../CANdle-SDK" "${CMAKE_BINARY_DIR}/CANdle-SDK_build")
 # added as a submodule
add_executable(my_candle main.cpp
        ./src/library.cpp)
target_link_libraries(my_candle candle)