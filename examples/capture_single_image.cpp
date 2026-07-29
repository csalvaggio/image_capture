#include <cstdlib>
#include <iostream>
#include <opencv2/imgcodecs.hpp>
#include <string>

#include "ExampleArguments.hpp"
#include "image_capture/ImageCapture.hpp"

int main(int argc, char* argv[]) {
  constexpr const char* default_output_filename = "captured_image.png";

  ExampleArguments arguments;

  try {
    arguments =
        parseExampleArguments(argc, argv, true, default_output_filename);
  } catch (const std::invalid_argument& exception) {
    std::cerr << "Error: " << exception.what() << "\n\n";
    printCaptureSingleImageUsage(std::cerr, argv[0], default_output_filename);
    return EXIT_FAILURE;
  }

  if (arguments.show_help) {
    printCaptureSingleImageUsage(std::cout, argv[0], default_output_filename);
    return EXIT_SUCCESS;
  }

  ImageCapture::Configuration configuration;
  configuration.device_index = arguments.camera_index;

  ImageCapture camera{configuration};

  if (!camera.open()) {
    std::cerr << camera.errorMessage() << '\n';
    return EXIT_FAILURE;
  }

  // Discard a few startup frames while auto-exposure and white balance settle.
  for (int frame = 0; frame < 10; ++frame) {
    if (!camera.read()) {
      std::cerr << camera.errorMessage() << '\n';
      return EXIT_FAILURE;
    }
  }

  if (!cv::imwrite(arguments.output_filename, camera.image())) {
    std::cerr << "Could not write " << arguments.output_filename << ".\n";
    return EXIT_FAILURE;
  }

  std::cout << "Saved " << arguments.output_filename << " using camera "
            << arguments.camera_index << ".\n";

  return EXIT_SUCCESS;
}
