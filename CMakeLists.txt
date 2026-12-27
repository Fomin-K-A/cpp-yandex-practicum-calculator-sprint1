cmake_minimum_required(VERSION 3.16)

project(Calculator LANGUAGES CXX)

# Устанавливаем обязательный стандарт C++17.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
cmake_minimum_required(VERSION 3.24)

# Подключаем модули для тестирования и управления внешними зависимостями.
include(CTest)
include(FetchContent)

# Загружаем архив фиксированной версии GoogleTest.
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
    URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
    TIMEOUT 60
)

# Настраиваем GoogleTest на использование динамической библиотеки
# времени выполнения MSVC для совместимости с основным проектом.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

# Загружаем и подключаем GoogleTest к проекту.
FetchContent_MakeAvailable(googletest)

# Создаём статическую библиотеку с логикой калькулятора.
add_library(CalculatorCore STATIC
    src/calculator.cpp
)

# Создаём исполняемый файл основного приложения.
add_executable(Calculator
    src/main.cpp
)

# Создаём исполняемый файл для запуска тестов.
add_executable(TestCalculator
    tests/test.cpp
)

# Предоставляем доступ к заголовочным файлам библиотеки
# всем целям, которые её используют.
target_include_directories(CalculatorCore PUBLIC src)

# Подключаем библиотеку калькулятора к приложению и тестам.
target_link_libraries(Calculator PRIVATE CalculatorCore)
target_link_libraries(TestCalculator PRIVATE 
    CalculatorCore
    # Подключаем gtest
    GTest::gtest_main
)

#Модуль CMake для работы с gtest
include(GoogleTest)

#Авто обнаружение тестов 
gtest_discover_tests(CalculatorCore)