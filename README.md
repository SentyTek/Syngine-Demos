# Syngine Demos
This repository includes, currently, a single Syngine demo project.

View the Syngine engine source code [here](https://github.com/SentyTek/Syngine).

# Compile steps
This process is very similar to the Syngine [Quick Start Guide](https://github.com/SentyTek/Syngine/blob/main/docs/start.md), just without setting up the project or app icon.

On Windows, you need Visual Studio with the Windows SDK installed. On macOS, Xcode is required.
On all platforms, CMake is required, and we heavily recommend Ninja as well. Clang is required on non-Windows platforms.

After cloning the repository, run `git submodule update --init --recursive` in the project root to download the engine and all its vendored code. From then, you can create a `build` directory, `cd build`, and `cmake .. -G Ninja` to configure. You may also configure through your IDE's CMake integration.

Note: You may need to supply your paths to Clang/Clang++ to CMake as well with `-DCMAKE_C_COMPILER=/path/to/compiler` and `-DCMAKE_CXX_COMPILER=/path/to/compiler` (by default, clang is `/usr/bin/clang` and `/usr/bin/clang++`)

After configure, simply run `ninja` to build. This will take a few minutes. The output should be placed into either `build/bin`, `build/Debug/bin`, or `build/Release/bin` depending on your IDE and CMake settings. If all good, the `Syngine Demo` executable should be able to be immediately launched and load into the world.

# It failed to compile!
We've seen a couple reasons for this:
- Some distros of Linux ship some libraries under different names than standard. In particular, Assimp's `minizip` dep can be named differently. You can either install `minizip` through your package manager, or patch the `engine/third_party/assimp/code/CMakeLists.txt:1603` file to also include `<minizip/unzip.h>`:
```
    # Some Linux distributions ship minizip headers under <minizip/unzip.h>
    # while assimp's code includes <unzip.h>. Add that subdirectory when needed.
    foreach(unzip_include_dir ${UNZIP_INCLUDE_DIRS})
      if(EXISTS "${unzip_include_dir}/minizip/unzip.h" AND NOT EXISTS "${unzip_include_dir}/unzip.h")
        INCLUDE_DIRECTORIES("${unzip_include_dir}/minizip")
      endif()
    endforeach()
```
(I tried to change CMake flags like their docs say but it didn't work)

# Known issues
- Billboards do not render on Vulkan
- Normals on house object are inverted on Vulkan
