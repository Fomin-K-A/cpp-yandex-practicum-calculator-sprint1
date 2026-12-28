#include <iostream>
#include <sstream>
#include <gtest/gtest.h>

#include "calculator.h"

// Проверка корректного ввода числа
TEST(ReadNumberTests, ValidInput) {
    Number num = 3;
    std::istringstream input("42");

    // Подменяем буфер ввода и сохраняем исходный
    auto* old_buf_in = std::cin.rdbuf(input.rdbuf());

    const bool is_ok = ReadNumber(num);

    // Восстанавливаем исходный буфер
    std::cin.rdbuf(old_buf_in);

    EXPECT_TRUE(is_ok);
    EXPECT_DOUBLE_EQ(42.0, num);
}

// Проверка некорректного ввода.
TEST(ReadNumberTests, InvalidInput) {
    Number num = 3;
    std::istringstream input("Hello");
    std::ostringstream err;

    // Подменяем буферы ввода и вывода ошибок
    auto* old_buf_in = std::cin.rdbuf(input.rdbuf());
    auto* old_buf_err = std::cerr.rdbuf(err.rdbuf());

    const bool is_ok = ReadNumber(num);

    // Восстанавливаем исходные буферы
    std::cin.rdbuf(old_buf_in);
    std::cerr.rdbuf(old_buf_err);

    EXPECT_FALSE(is_ok);
    EXPECT_DOUBLE_EQ(3.0, num);
    EXPECT_EQ("Error: Numeric operand expected\n", err.str());
}