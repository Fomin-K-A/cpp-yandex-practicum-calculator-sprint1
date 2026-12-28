#include <iostream>
#include <sstream>
#include <gtest/gtest.h>

#include "calculator.h"
#include "stream_redirect.h"

// Проверка корректного ввода числа
TEST(ReadNumberTests, ValidInput) {
    Number num = 3;
    std::istringstream input("42");

    // Подменяем буфер ввода и сохраняем исходный
    StreamRedirect redirect(std::cin, input.rdbuf());

    const bool is_ok = ReadNumber(num);

    EXPECT_TRUE(is_ok);
    EXPECT_DOUBLE_EQ(42.0, num);
}

// Проверка некорректного ввода.
TEST(ReadNumberTests, InvalidInput) {
    Number num = 3;
    std::istringstream input("Hello");
    std::ostringstream err;

    StreamRedirect redirect_in(std::cin, input.rdbuf());
    StreamRedirect redirect_err(std::cerr, err.rdbuf());

    const bool is_ok = ReadNumber(num);

    EXPECT_FALSE(is_ok);
    EXPECT_DOUBLE_EQ(3.0, num);
    EXPECT_EQ("Error: Numeric operand expected\n", err.str());
}