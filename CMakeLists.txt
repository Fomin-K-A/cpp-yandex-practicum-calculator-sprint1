cmake_minimum_required (VERSION 3.16)

project (Calculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Calculator
	src/main.cpp
	src/calculator.cpp
)

add_executable(TestCalculator
	src/calculator.cpp
	tests/test.cpp
)	

target_include_directories(TestCalculator PRIVATE src)