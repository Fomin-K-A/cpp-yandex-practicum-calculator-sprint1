#include <iostream>
#include <sstream>
#include <string>
#include <gtest/gtest.h>

#include "calculator.h"
#include "stream_redirect.h"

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

class ReadOperationTests : public StreamTests {
protected:
    std::string op{};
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

TEST_F(ReadOperationTests, SingleCharacterOperation) {
    input.str("+");
    const bool is_ok = ReadOperation(op);

    EXPECT_EQ("+", op);
    EXPECT_TRUE(is_ok);
    EXPECT_TRUE(err.str().empty());
}

TEST_F(ReadOperationTests, MultiCharacterOperation) {
    input.str("**");
    const bool is_ok = ReadOperation(op);

    EXPECT_EQ("**", op);
    EXPECT_TRUE(is_ok);
    EXPECT_TRUE(err.str().empty());
}

TEST_F(ReadOperationTests, LeadingWhitespace) {
    input.str(" -");
    const bool is_ok = ReadOperation(op);

    EXPECT_EQ("-", op);
    EXPECT_TRUE(is_ok);
    EXPECT_TRUE(err.str().empty());
}

TEST_F(ReadOperationTests, UnknownOperation) {
    input.str("unknown");
    const bool is_ok = ReadOperation(op);

    EXPECT_EQ("unknown", op);
    EXPECT_TRUE(is_ok);
    EXPECT_TRUE(err.str().empty());
}