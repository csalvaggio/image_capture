# ImageCapture

`ImageCapture` is a small C++17 wrapper around OpenCV's `cv::VideoCapture`. It is intended for use by students in *IMGS.361 Image Processing* for assignments using a built-in computer's camera or USB webcam.

## Features

- Synchronous camera capture
- Most recent frame stored as a `cv::Mat`
- Automatic camera cleanup through RAII *
- Requested resolution, frame rate, FOURCC, and backend
- Access to camera settings reported by OpenCV
- Clear error messages
- No GUI or image-processing behavior inside the capture class

	---
	\* *Resource Acquisition Is Initialization*.

	It is a fundamental programming technique where the lifecycle of a system resource is strictly tied to the lifetime of a local object.

	Despite its somewhat confusing name, the core concept is straightforward: you wrap a resource inside a class. The resource is allocated in the constructor when the object is created (initialized), and it is automatically freed in the destructor when the object goes out of scope.

	How RAII Works:
	- AQUISITION: The constructor requests the resource (e.g., dynamic memory, a file handle, or a database lock). If acquisition fails, the object initialization fails.
	- USAGE: You use the resource through the instance of that wrapper class.
	- RELEASE: When the execution leaves the code block where the object was defined, the runtime automatically invokes the object's destructor. The destructor releases the resource.
	
	---



## Requirements

- CMake 3.16 or later
- A C++17 compiler
- OpenCV 4.x or 5.x with the `core`, `videoio`, `highgui`, and `imgcodecs` components

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Live preview

```sh
./build/live_preview
```

To request camera index 1:

```sh
./build/live_preview --camera 1
```

Short options are also supported:

```sh
./build/live_preview -c 1
```

On Windows with a multi-configuration generator, the executable may instead be
inside `build/Debug` or `build/Release`.

## Capture one image

```sh
./build/capture_single_image
```

Select camera 1 and choose an output filename:

```sh
./build/capture_single_image --camera 1 --output image.png
```

The equivalent short form is:

```sh
./build/capture_single_image -c 1 -o image.png
```

Both examples support `--help`.

## Minimal use

```cpp
#include "image_capture/ImageCapture.hpp"

#include <iostream>

int main()
{
    ImageCapture camera;

    if (!camera.open()) {
        std::cerr << camera.errorMessage() << '\n';
        return 1;
    }

    if (!camera.read()) {
        std::cerr << camera.errorMessage() << '\n';
        return 1;
    }

    const cv::Mat& image = camera.image();

    // Process image here.
}
```

## Important camera behavior

Camera properties are requests, not guarantees. The camera hardware, operating
system, driver, and OpenCV backend may ignore a property or select a nearby
supported mode. Call `cameraInfo()` after opening the device to inspect the
reported settings.

Typical decoded color frames use OpenCV's BGR channel order rather than RGB.

## License

This project is licensed under the GNU General Public License v3.0.
See `LICENSE` for details.

## Contact

### Author

Carl Salvaggio, Ph.D.  
Professor of Imaging Science  
Director, Digital Imaging and Remote Sensing (DIRS) Laboratory

### E-mail

carl.salvaggio@rit.edu

### Organization

Chester F. Carlson Center for Imaging Science  
Rochester Institute of Technology  
Rochester, New York, 14623  
United States
