cmake_minimum_required(VERSION 3.10)

project(miniocpp_example LANGUAGES C CXX)

set(CMAKE_BUILD_TYPE Debug)



# This will try to find miniocpp package and all its dependencies.
find_package(miniocpp CONFIG REQUIRED)

# Create an executable called miniocpp-example:
add_executable(miniocpp-example main.cpp)

# Link the executable to miniocpp and all its dependencies:
target_link_libraries(miniocpp-example PRIVATE miniocpp::miniocpp)

# Make sure you are using at least C++17:
target_compile_features(miniocpp-example PUBLIC cxx_std_17)