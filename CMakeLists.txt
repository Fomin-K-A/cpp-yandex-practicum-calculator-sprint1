cmake_minimum_required (VERSION 3.16)

project (Calculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(CalculatorCore STATIC
	src/calculator.cpp
)

add_executable(Calculator
	src/main.cpp
)

add_executable(TestCalculator
	tests/test.cpp
)	

target_include_directories(CalculatorCore PUBLIC src)
target_link_libraries(Calculator PRIVATE CalculatorCore)
target_link_libraries(TestCalculator PRIVATE CalculatorCore)