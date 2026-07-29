#ifndef IMAGE_CAPTURE_EXAMPLE_ARGUMENTS_HPP
#define IMAGE_CAPTURE_EXAMPLE_ARGUMENTS_HPP

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

/**
 * @brief Shared command-line arguments used by the ImageCapture examples.
 *
 * Supported options:
 *
 *   -c, --camera <index>    Camera device index
 *   -o, --output <file>     Output filename, when supported
 *   -h, --help              Display help
 */
struct ExampleArguments {
  int camera_index{0};
  std::string output_filename{};
  bool show_help{false};
};

/**
 * @brief Converts a string to a nonnegative camera index.
 *
 * @throws std::invalid_argument if the value is not a valid nonnegative
 * integer.
 */
inline int parseCameraIndex(const std::string& value) {
  std::size_t characters_processed = 0;
  int index = 0;

  try {
    index = std::stoi(value, &characters_processed);
  } catch (const std::exception&) {
    throw std::invalid_argument("Camera index must be a nonnegative integer.");
  }

  if (characters_processed != value.size() || index < 0) {
    throw std::invalid_argument("Camera index must be a nonnegative integer.");
  }

  return index;
}

/**
 * @brief Parses the standard command-line options used by the examples.
 *
 * @param argc Number of command-line arguments.
 * @param argv Command-line argument array.
 * @param allow_output Whether --output is valid for this example.
 * @param default_output Default output filename, or an empty string when
 * unused.
 *
 * @throws std::invalid_argument for unknown arguments, missing values, or
 *         invalid option values.
 */
inline ExampleArguments parseExampleArguments(int argc, char* argv[],
                                              bool allow_output = false,
                                              std::string default_output = {}) {
  ExampleArguments arguments;
  arguments.output_filename = std::move(default_output);

  for (int index = 1; index < argc; ++index) {
    const std::string_view option{argv[index]};

    if (option == "-h" || option == "--help") {
      arguments.show_help = true;
      continue;
    }

    if (option == "-c" || option == "--camera") {
      if (index + 1 >= argc) {
        throw std::invalid_argument("Missing value after " +
                                    std::string{option} + ".");
      }

      arguments.camera_index = parseCameraIndex(argv[++index]);
      continue;
    }

    if (option == "-o" || option == "--output") {
      if (!allow_output) {
        throw std::invalid_argument(
            "The " + std::string{option} +
            " option is not supported by this example.");
      }

      if (index + 1 >= argc) {
        throw std::invalid_argument("Missing value after " +
                                    std::string{option} + ".");
      }

      arguments.output_filename = argv[++index];

      if (arguments.output_filename.empty()) {
        throw std::invalid_argument("Output filename cannot be empty.");
      }

      continue;
    }

    throw std::invalid_argument("Unknown command-line option: " +
                                std::string{option});
  }

  return arguments;
}

inline void printCommonOptions(std::ostream& output) {
  output << "Options:\n"
         << "  -c, --camera <index>   Camera device index (default: 0)\n"
         << "  -h, --help             Display this help message\n";
}

inline void printLivePreviewUsage(std::ostream& output,
                                  const std::string& program_name) {
  output << "Usage:\n"
         << "  " << program_name << " [options]\n\n"
         << "Displays a live preview from a built-in or USB camera.\n\n";

  printCommonOptions(output);

  output << "\nExamples:\n"
         << "  " << program_name << '\n'
         << "  " << program_name << " --camera 1\n"
         << "  " << program_name << " -c 1\n";
}

inline void printCaptureSingleImageUsage(std::ostream& output,
                                         const std::string& program_name,
                                         const std::string& default_output) {
  output << "Usage:\n"
         << "  " << program_name << " [options]\n\n"
         << "Captures one image from a built-in or USB camera.\n\n"
         << "Options:\n"
         << "  -c, --camera <index>   Camera device index (default: 0)\n"
         << "  -o, --output <file>    Output filename (default: "
         << default_output << ")\n"
         << "  -h, --help             Display this help message\n"
         << "\nExamples:\n"
         << "  " << program_name << '\n'
         << "  " << program_name << " --camera 1\n"
         << "  " << program_name << " --camera 1 --output photograph.png\n"
         << "  " << program_name << " -c 1 -o photograph.png\n";
}

#endif
