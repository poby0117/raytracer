cmake_minimum_required(VERSION 3.21)

project(RayTracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(raytracer src/main.cpp "src/vec3.h" "src/color.h" "src/ray.h" "src/hittable.h"
"src/sphere.h")

if(MSVC)
    target_compile_options(raytracer PRIVATE /utf-8)
endif()
