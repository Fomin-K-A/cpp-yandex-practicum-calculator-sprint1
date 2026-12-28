#include <iostream>
#include <sstream>
#include <string>
#include <gtest/gtest.h>
#include <utility>

#include "calculator.h"
#include "stream_redirect.h"

using OperationParams = std::pair<std::string, std::string>;

class StreamTests : public ::testing::Test {
protected:
    std::istringstream input;
    std::ostringstream err;
    StreamRedirect redirect{ std::cin, input.rdbuf() };
    StreamRedirect redirect_err{ std::cerr, err.rdbuf() };
};

class ReadNumberTests : public StreamTests {
protected:
    Number num{};
};

class ReadOperationTests 
    : public StreamTests,
      public ::testing::WithParamInterface<OperationParams> {
protected:
    std::string op{};
};

class InvalidReadOperationTests
    : public StreamTests,
      public ::testing::WithParamInterface<std::string> {
protected:
    std::string op{"+"};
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

TEST_P(ReadOperationTests, ValidInput) {
    const auto& [input_data, expected] = GetParam();
    input.str(input_data);
    
    const bool is_ok = ReadOperation(op);

    EXPECT_EQ(expected, op);
    EXPECT_TRUE(is_ok);
    EXPECT_TRUE(err.str().empty());
}

INSTANTIATE_TEST_SUITE_P(
    Operations,
    ReadOperationTests,
    ::testing::Values(
        OperationParams{ "+","+" },
        OperationParams{ " -","-" },
        OperationParams{ "**","**" },
        OperationParams{ "unknown","unknown" }
    )
);

TEST_P(InvalidReadOperationTests, InvalidInput) {
    const auto& str = GetParam();
    input.str(str);

    const bool is_ok = ReadOperation(op);

    EXPECT_EQ("+", op);
    EXPECT_FALSE(is_ok);
    EXPECT_EQ("Error: Wrong input op \n", err.str());
}

INSTANTIATE_TEST_SUITE_P(
    InvalidOp,
    InvalidReadOperationTests,
    ::testing::Values("", "   ")
);