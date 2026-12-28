#include <iostream>
#include <sstream>
#include <gtest/gtest.h>

#include "calculator.h"
#include "stream_redirect.h"

class ReadNumberTests : public ::testing::Test {
protected:
    Number num{};
    std::istringstream input;
    std::ostringstream err;
    StreamRedirect redirect{std::cin, input.rdbuf()};
    StreamRedirect redirect_err{ std::cerr, err.rdbuf() };
};

// Проверка корректного ввода числа
TEST_F(ReadNumberTests, ValidInput) {
    num = 3;
    input.str("42");
    const bool is_ok = ReadNumber(num);

    EXPECT_TRUE(is_ok);
    EXPECT_DOUBLE_EQ(42.0, num);
}

// Проверка некорректного ввода.
TEST_F(ReadNumberTests, InvalidInput) {
    num = 7;
    input.str("Hello");

    const bool is_ok = ReadNumber(num);

    EXPECT_FALSE(is_ok);
    EXPECT_DOUBLE_EQ(7.0, num);
    EXPECT_EQ("Error: Numeric operand expected\n", err.str());
}