cmake_minimum_required(VERSION 3.16)

project(
    ImageCapture
    VERSION 0.3.0
    DESCRIPTION "A small instructional C++ camera-capture wrapper"
    LANGUAGES CXX
)

find_package(
    OpenCV
    REQUIRED
    COMPONENTS
        core
        videoio
        highgui
        imgcodecs
)

# Explicitly support OpenCV 4.x and 5.x.
if(OpenCV_VERSION VERSION_LESS 4.0)
    message(FATAL_ERROR
        "ImageCapture requires OpenCV 4 or OpenCV 5. "
        "Found OpenCV ${OpenCV_VERSION}."
    )
endif()

if(OpenCV_VERSION VERSION_GREATER_EQUAL 6.0)
    message(FATAL_ERROR
        "ImageCapture has not yet been tested with OpenCV 6 or later. "
        "Found OpenCV ${OpenCV_VERSION}."
    )
endif()

message(STATUS "Using OpenCV ${OpenCV_VERSION}")
message(STATUS "OpenCV include directories: ${OpenCV_INCLUDE_DIRS}")
message(STATUS "OpenCV libraries: ${OpenCV_LIBS}")

add_library(
    image_capture
    src/ImageCapture.cpp
)

add_library(
    ImageCapture::image_capture
    ALIAS image_capture
)

target_compile_features(
    image_capture
    PUBLIC
        cxx_std_17
)

target_include_directories(
    image_capture
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
        ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(
    image_capture
    PUBLIC
        ${OpenCV_LIBS}
)

if(MSVC)
    target_compile_options(
        image_capture
        PRIVATE
            /W4
            /permissive-
    )
else()
    target_compile_options(
        image_capture
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )
endif()

add_executable(
    live_preview
    examples/live_preview.cpp
)

target_link_libraries(
    live_preview
    PRIVATE
        ImageCapture::image_capture
)

add_executable(
    capture_single_image
    examples/capture_single_image.cpp
)

target_link_libraries(
    capture_single_image
    PRIVATE
        ImageCapture::image_capture
)
