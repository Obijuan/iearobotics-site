cmake_minimum_required (VERSION 2.6)
project (oom)
add_executable(oom main.cpp Cube.cpp TranslatedObject.cpp BaseObject.cpp DifferenceObject.cpp
               UnionObject.cpp RotateObject.cpp ColorObject.cpp Sphere.cpp Cylinder.cpp Wheel.cpp IntersectionObject.cpp)
