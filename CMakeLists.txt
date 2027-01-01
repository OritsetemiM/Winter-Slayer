cmake_minimum_required(VERSION 3.24)
project(survivors LANGUAGES C CXX)

# C++20, no compiler-specific extensions, so Windows and Mac agree
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to Debug when nothing is chosen (Mac)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Download and build raylib
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  raylib
  URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.tar.gz
)
FetchContent_MakeAvailable(raylib)

# Add each new .cpp file to this list
add_executable(game
  src/main.cpp
  src/player.cpp
  src/enemy.cpp
  src/projectile.cpp

)
target_link_libraries(game PRIVATE raylib)

add_executable(tests
  tests/test_main.cpp
  src/enemy.cpp        # the .cpp files you want to test, use your real names
  src/player.cpp
  src/projectile.cpp
)
target_include_directories(tests PRIVATE src)
target_link_libraries(tests PRIVATE raylib)

# Turn on warnings for our code only
if(MSVC)
  target_compile_options(game PRIVATE /W4)
else()
  target_compile_options(game PRIVATE -Wall -Wextra)
endif()