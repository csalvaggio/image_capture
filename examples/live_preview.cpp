#include <cstdlib>
#include <iostream>
#include <opencv2/highgui.hpp>
#include <string>

#include "ExampleArguments.hpp"
#include "image_capture/ImageCapture.hpp"

int main(int argc, char* argv[]) {
  ExampleArguments arguments;

  try {
    arguments = parseExampleArguments(argc, argv);
  } catch (const std::invalid_argument& exception) {
    std::cerr << "Error: " << exception.what() << "\n\n";
    printLivePreviewUsage(std::cerr, argv[0]);
    return EXIT_FAILURE;
  }

  if (arguments.show_help) {
    printLivePreviewUsage(std::cout, argv[0]);
    return EXIT_SUCCESS;
  }

  ImageCapture::Configuration configuration;
  configuration.device_index = arguments.camera_index;

  // These are requests. The camera may choose different values.
  configuration.width = 1280;
  configuration.height = 720;
  configuration.frames_per_second = 30.0;

  ImageCapture camera{configuration};

  if (!camera.open()) {
    std::cerr << camera.errorMessage() << '\n';
    return EXIT_FAILURE;
  }

  // Read one frame before reporting settings. Some backends do not settle
  // on final values until capture begins.
  if (!camera.read()) {
    std::cerr << camera.errorMessage() << '\n';
    return EXIT_FAILURE;
  }

  std::cout << camera << "\n\n";
  std::cout << "Press Esc or q to quit.\n";

  const std::string window_name{"Live Camera Preview"};
  cv::namedWindow(window_name, cv::WINDOW_NORMAL);

  while (true) {
    if (!camera.read()) {
      std::cerr << camera.errorMessage() << '\n';
      break;
    }

    cv::imshow(window_name, camera.image());

    const int key = cv::waitKey(1);
    if (key == 27 || key == 'q' || key == 'Q') {
      break;
    }
  }

  return EXIT_SUCCESS;
}
