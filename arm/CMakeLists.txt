cmake_minimum_required(VERSION 3.10)
project(rk3568_plate_demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -O3 -ffast-math -funroll-loops)

find_package(OpenCV REQUIRED)
find_package(Freetype REQUIRED)

message(STATUS "[INFO] OpenCV found: ${OpenCV_VERSION}")

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${FREETYPE_INCLUDE_DIRS}
    /usr/include/rga
)

link_directories(${CMAKE_SOURCE_DIR})
set(CMAKE_BUILD_RPATH "${CMAKE_SOURCE_DIR}")

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/pcie_capture.cpp
    src/yolo_npu.cpp
    src/ocr_npu.cpp
    src/plate_common.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${OpenCV_LIBS}
    rknnrt
    rga
    pthread
    ${FREETYPE_LIBRARIES}
)
