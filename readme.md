## About

This is a simple graphics engine based on Vulkan.

This project was started to get some insight into how modern graphics APIs work.

![OBJViewer screenshot](doc/OBJViewer.png)

## Documentation
[Doxygen output](https://mcarlie.github.io/VulkanEngine/)

## Build

### Nix (MacOS, Linux)

If you have Nix installed you can build the engine with the `build.sh` script.

### Windows

On Windows you can run the `build.bat` script.

### Manual build
<details>
  <summary>Click to expand</summary>

CMake version 3.16 or higher is required for building.

### MacOS
Tested on MacOS 14 Sonoma with Clang 15. Dependencies can be installed with [Homebrew](https://brew.sh/)

```
brew install vulkan-tools glfw eigen
mkdir build
cmake -S . -B build
cmake --build build
```

### Ubuntu
Ubuntu 22.04 or higher is required.

```
sudo apt-get install -y \
    libglfw3 \
    libglfw3-dev \
    libeigen3-dev \
    libvulkan-dev \
    glslang-dev \
    glslang-tools \
mkdir build
cmake -S . -B build
cmake --build build
```

### Windows
Visual Studio is required. Tested on Windows 11 with Visual Studio 2022 MSBuild version 17.9.8.

You can install dependencies with [vcpkg](https://vcpkg.io).

PowerShell:
```
git clone https://github.com/microsoft/vcpkg.git
.\vcpkg\bootstrap-vcpkg.bat
.\vcpkg\vcpkg integrate install
.\vcpkg\vcpkg install glfw3 eigen3 glslang vulkan
$env:VULKAN_SDK="$PWD\vcpkg\installed\x64-windows"
mkdir build
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$PWD\vcpkg\scripts\buildsystems\vcpkg.cmake"
cmake --build build
```
</details>

</break>

## Run
OBJViewer demonstrates loading and rendering an OBJ file with the API.

```
./build/examples/OBJViewer --obj assets/bunny.obj
```

Use `--obj` to specify the OBJ file and `--mtl` to specify the MTL file (if
it's not in the same directory).
By default, OBJViewer shows one object. Use `--grid N` to render an N-by-N
performance grid; `--spacing` controls the extra gap between object bounds.
Press **F** to toggle a point light at the camera position.

Transparent shapes within each OBJ mesh are drawn after opaque shapes and
sorted back-to-front each frame.

All examples support two camera modes. Press **C** to toggle first-person
controls: hold **W/A/S/D** to move relative to the camera's view direction,
**E/Q** to move up/down, and hold the left mouse button while dragging to look
around. Press **C** again to return to the example's default camera and
object-inspection controls.

## Test
Tests can be enabled with the BUILD_TESTS CMake option.

```
cmake -S . -B build -DBUILD_TESTS=ON
```

After building, run tests with ctest.

```
ctest --test-dir build/tests
```

Tests are also run by Github Actions for each commit.
