
cmake_minimum_required(VERSION 3.10)
project(AllTests)

# Enable C++17
set(CMAKE_CXX_STANDARD 17)

# Include your class headers
include_directories(../src)

# Add your test file and link it with Google Test
add_executable(AllTests 
                test/BrightnessTest.cpp
                test/BoxTest.cpp
                test/test_main.cpp
                test/MedianTest.cpp
                test/GaussianTest.cpp
                test/Gaussian3DTest.cpp
                test/testgray.cpp
                test/testsalt.cpp
                src/Filter.cpp 
                src/Image.cpp
                src/Volume.cpp)

add_executable(Project
                src/main.cpp
                src/Filter.cpp 
                src/Image.cpp
                src/Volume.cpp
                src/Projection.cpp
                src/slice.cpp
                src/Volume.cpp
)