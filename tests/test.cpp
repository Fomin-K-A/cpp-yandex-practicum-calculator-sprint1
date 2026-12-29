#include <iostream>
#include <sstream>
#include <string>
#include <gtest/gtest.h>
#include <utility>

#include "calculator.h"
#include "stream_redirect.h"

using OperationParams = std::pair<std::string, std::string>;
using CalculationParams = std::pair<std::string, std::string>;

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

class CalculatorCycleTests
    : public StreamTests {
protected:
    std::ostringstream out;
    StreamRedirect redirect_out{ std::cout,out.rdbuf() };
};

class CalculationTests
    : public CalculatorCycleTests,
      public ::testing::WithParamInterface<CalculationParams> {};

struct ErrorParams {
    std::string in;
    std::string expected_out;
    std::string expected_err;
};

void PrintTo(const ErrorParams& params, std::ostream* os) {
    *os << "Input: " << ::testing::PrintToString(params.in)
        << ", Output: " << ::testing::PrintToString(params.expected_out)
        << ", Error: " << ::testing::PrintToString(params.expected_err);
}

class ErrorTests : 
    public CalculatorCycleTests,
    public ::testing::WithParamInterface<ErrorParams>{
};

TEST_F(ReadNumberTests, ValidInput) {
    num = 3;
    input.str("42");
    const bool is_ok = ReadNumber(num);

    EXPECT_TRUE(is_ok);
    EXPECT_DOUBLE_EQ(42.0, num);
}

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

TEST_P(CalculationTests, ValidInput) {
    const auto& [in, expected] = GetParam();

    input.str(in);
    const bool is_ok = RunCalculatorCycle();

    EXPECT_TRUE(is_ok);
    EXPECT_EQ(expected, out.str());
    EXPECT_TRUE(err.str().empty());
}

INSTANTIATE_TEST_SUITE_P(
    ValidInput,
    CalculationTests,
    ::testing::Values(
        CalculationParams{ "10 + 5 = q","15\n" },
        CalculationParams{ "10 - 5 = q","5\n" },
        CalculationParams{ "10 * 5 = q","50\n" },
        CalculationParams{ "10 / 5 = q","2\n" },
        CalculationParams{ "2 ** 3 = q","8\n" }
    )
);

INSTANTIATE_TEST_SUITE_P(
    ChainedOperations,
    CalculationTests,
    ::testing::Values(
        CalculationParams{ "10 + 5 - 3 = q","12\n" },
        CalculationParams{ "10 + 5 * 2 = q","30\n" },
        CalculationParams{ "100 / 5 * 2 = q","40\n" },
        CalculationParams{ "10 + 5 = * 2 = q","15\n30\n" }
    )
);

INSTANTIATE_TEST_SUITE_P(
    SaveLoadTest,
    CalculationTests,
    ::testing::Values(
        CalculationParams{ "10 s : 25 l = q","10\n" },
        CalculationParams{ "10 s : 20 s : 30 l = q","20\n" },
        CalculationParams{ "10 s c = l = q","0\n10\n" },
        CalculationParams{ "10 s : 5 l + 7 = q","17\n" },
        CalculationParams{ "-15 s c l = q","-15\n" },
        CalculationParams{ "0 s : 10 l = q","0\n" }
    )
);

TEST_P(ErrorTests, InvalidInput) {
    const auto& [in, exp_out, exp_err] = GetParam();
    input.str(in);

    const bool is_ok = RunCalculatorCycle();

    EXPECT_FALSE(is_ok);
    EXPECT_EQ(exp_out, out.str());
    EXPECT_EQ(exp_err, err.str());
}

INSTANTIATE_TEST_SUITE_P(
    InvalidOperations,
    ErrorTests,
    ::testing::Values(
        ErrorParams{ "hello", "", "Error: Numeric operand expected\n" },
        ErrorParams{ "10 + hello", "", "Error: Numeric operand expected\n" },
        ErrorParams{ "10 unknown", "", "Error: Unknown token unknown\n" },
        ErrorParams{ "10 l", "", "Error: Memory is empty\n" },
        ErrorParams{ "10 +", "", "Error: Numeric operand expected\n" },
        ErrorParams{ "10", "", "Error: Wrong input op \n" }
    )
);

INSTANTIATE_TEST_SUITE_P(
    BoundaryOperations,
    CalculationTests,
    ::testing::Values(
        CalculationParams{ "-10 + 5 = q", "-5\n" },
        CalculationParams{ "-10 * -5 = q", "50\n" },
        CalculationParams{ "10 - 20 = q", "-10\n" },
        CalculationParams{ "1.5 + 2.5 = q", "4\n" },
        CalculationParams{ "5 / 2 = q", "2.5\n" },
        CalculationParams{ "0.1 + 0.2 = q", "0.3\n" },
        CalculationParams{ "10 + 0 = q", "10\n" },
        CalculationParams{ "10 * 0 = q", "0\n" },
        CalculationParams{ "0 / 5 = q", "0\n" },
        CalculationParams{ "2 ** -2 = q", "0.25\n" },
        CalculationParams{ "5 ** 0 = q", "1\n" },
        CalculationParams{ "0 ** 3 = q", "0\n" },
        CalculationParams{ "   10   +   5   =   q", "15\n" },
        CalculationParams{ "10\n+\n5\n=\nq", "15\n" },
        CalculationParams{ "10 q", "" },
        CalculationParams{ "10 = = q", "10\n10\n" }
    )
);

INSTANTIATE_TEST_SUITE_P(
    BoundaryErrors,
    ErrorTests,
    ::testing::Values(
        ErrorParams{ "", "", "Error: Numeric operand expected\n" },
        ErrorParams{ "   ", "", "Error: Numeric operand expected\n" },
        ErrorParams{ "\n\t", "", "Error: Numeric operand expected\n" },
        ErrorParams{ "10 +   ", "", "Error: Numeric operand expected\n" },
        ErrorParams{ "10 = unknown", "10\n", "Error: Unknown token unknown\n" }
    )
);