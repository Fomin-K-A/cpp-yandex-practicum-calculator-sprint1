#include <gtest/gtest.h>

#include <iostream>
#include <sstream>
#include <string>

#include "calculator.h"
#include "stream_redirect.h"

namespace {

    struct OperationParams {
        std::string in;
        std::string expected;
        std::string name;
    };

    struct InvalidOperationParams {
        std::string in;
        std::string name;
    };

    struct CalculationParams {
        std::string in;
        std::string expected;
        std::string name;
    };

    struct ErrorParams {
        std::string in;
        std::string expected_out;
        std::string expected_err;
        std::string name;
    };

    // GoogleTest использует имя сценария вместо числового индекса.
    constexpr auto ScenarioName = [](const auto& info) {
        return info.param.name;
    };

    // Читаемые параметры в диагностике GoogleTest.
    void PrintTo(const OperationParams& params, std::ostream* os) {
        *os << "Input: " << ::testing::PrintToString(params.in)
            << ", Operation: " << ::testing::PrintToString(params.expected);
    }

    void PrintTo(const InvalidOperationParams& params, std::ostream* os) {
        *os << "Input: " << ::testing::PrintToString(params.in);
    }

    void PrintTo(const CalculationParams& params, std::ostream* os) {
        *os << "Input: " << ::testing::PrintToString(params.in)
            << ", Output: " << ::testing::PrintToString(params.expected);
    }

    void PrintTo(const ErrorParams& params, std::ostream* os) {
        *os << "Input: " << ::testing::PrintToString(params.in)
            << ", Output: " << ::testing::PrintToString(params.expected_out)
            << ", Error: " << ::testing::PrintToString(params.expected_err);
    }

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
        public ::testing::WithParamInterface<InvalidOperationParams> {
    protected:
        std::string op{ "+" };
    };

    class CalculatorCycleTests : public StreamTests {
    protected:
        std::ostringstream out;
        StreamRedirect redirect_out{ std::cout, out.rdbuf() };
    };

    class CalculationTests
        : public CalculatorCycleTests,
        public ::testing::WithParamInterface<CalculationParams> {};

    class ErrorTests
        : public CalculatorCycleTests,
        public ::testing::WithParamInterface<ErrorParams> {};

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

    // Чтение операций.
    TEST_P(ReadOperationTests, ValidInput) {
        const auto& params = GetParam();
        input.str(params.in);

        const bool is_ok = ReadOperation(op);

        EXPECT_EQ(params.expected, op);
        EXPECT_TRUE(is_ok);
        EXPECT_TRUE(err.str().empty());
    }

    INSTANTIATE_TEST_SUITE_P(
        Operations,
        ReadOperationTests,
        ::testing::Values(
            OperationParams{ "+", "+", "SingleCharacter" },
            OperationParams{ " -", "-", "LeadingWhitespace" },
            OperationParams{ "**", "**", "MultipleCharacters" },
            OperationParams{ "unknown", "unknown", "UnknownToken" }
        ),
        ScenarioName
    );

    TEST_P(InvalidReadOperationTests, InvalidInput) {
        const auto& params = GetParam();
        input.str(params.in);

        const bool is_ok = ReadOperation(op);

        EXPECT_EQ("+", op);
        EXPECT_FALSE(is_ok);
        EXPECT_EQ("Error: Wrong input op \n", err.str());
    }

    INSTANTIATE_TEST_SUITE_P(
        InvalidOp,
        InvalidReadOperationTests,
        ::testing::Values(
            InvalidOperationParams{ "", "EmptyInput" },
            InvalidOperationParams{ "   ", "SpacesOnly" }
        ),
        ScenarioName
    );

    // Успешные сценарии работы калькулятора.
    TEST_P(CalculationTests, ValidInput) {
        const auto& params = GetParam();
        input.str(params.in);

        const bool is_ok = RunCalculatorCycle();

        EXPECT_TRUE(is_ok);
        EXPECT_EQ(params.expected, out.str());
        EXPECT_TRUE(err.str().empty());
    }

    INSTANTIATE_TEST_SUITE_P(
        BasicOperations,
        CalculationTests,
        ::testing::Values(
            CalculationParams{ "10 + 5 = q", "15\n", "Addition" },
            CalculationParams{ "10 - 5 = q", "5\n", "Subtraction" },
            CalculationParams{ "10 * 5 = q", "50\n", "Multiplication" },
            CalculationParams{ "10 / 5 = q", "2\n", "Division" },
            CalculationParams{ "2 ** 3 = q", "8\n", "Exponentiation" }
        ),
        ScenarioName
    );

    INSTANTIATE_TEST_SUITE_P(
        ChainedOperations,
        CalculationTests,
        ::testing::Values(
            CalculationParams{ "10 + 5 - 3 = q", "12\n", "AddThenSubtract" },
            CalculationParams{ "10 + 5 * 2 = q", "30\n", "AddThenMultiply" },
            CalculationParams{ "100 / 5 * 2 = q", "40\n", "DivideThenMultiply" },
            CalculationParams{ "10 + 5 = * 2 = q", "15\n30\n", "PrintIntermediateResult" }
        ),
        ScenarioName
    );

    INSTANTIATE_TEST_SUITE_P(
        MemoryOperations,
        CalculationTests,
        ::testing::Values(
            CalculationParams{ "10 s : 25 l = q", "10\n", "SaveAndLoad" },
            CalculationParams{ "10 s : 20 s : 30 l = q", "20\n", "OverwriteMemory" },
            CalculationParams{ "10 s c = l = q", "0\n10\n", "ClearPreservesMemory" },
            CalculationParams{ "10 s : 5 l + 7 = q", "17\n", "AddAfterLoad" },
            CalculationParams{ "-15 s c l = q", "-15\n", "SaveNegativeNumber" },
            CalculationParams{ "0 s : 10 l = q", "0\n", "SaveZero" }
        ),
        ScenarioName
    );

    INSTANTIATE_TEST_SUITE_P(
        BoundaryOperations,
        CalculationTests,
        ::testing::Values(
            CalculationParams{ "-10 + 5 = q", "-5\n", "NegativeInitialValue" },
            CalculationParams{ "-10 * -5 = q", "50\n", "MultiplyTwoNegatives" },
            CalculationParams{ "10 - 20 = q", "-10\n", "NegativeDifference" },
            CalculationParams{ "1.5 + 2.5 = q", "4\n", "AddFractions" },
            CalculationParams{ "5 / 2 = q", "2.5\n", "FractionalQuotient" },
            CalculationParams{ "0.1 + 0.2 = q", "0.3\n", "DecimalSumOutput" },
            CalculationParams{ "10 + 0 = q", "10\n", "AddZero" },
            CalculationParams{ "10 * 0 = q", "0\n", "MultiplyByZero" },
            CalculationParams{ "0 / 5 = q", "0\n", "ZeroDividend" },
            CalculationParams{ "2 ** -2 = q", "0.25\n", "NegativeExponent" },
            CalculationParams{ "5 ** 0 = q", "1\n", "ZeroExponent" },
            CalculationParams{ "0 ** 3 = q", "0\n", "ZeroBase" },
            CalculationParams{ "   10   +   5   =   q", "15\n", "ExtraSpaces" },
            CalculationParams{ "10\n+\n5\n=\nq", "15\n", "MultilineInput" },
            CalculationParams{ "10 q", "", "QuitWithoutPrinting" },
            CalculationParams{ "10 = = q", "10\n10\n", "PrintTwice" }
        ),
        ScenarioName
    );

    // Ошибки ввода и выполнения команд.
    TEST_P(ErrorTests, InvalidInput) {
        const auto& params = GetParam();
        input.str(params.in);

        const bool is_ok = RunCalculatorCycle();

        EXPECT_FALSE(is_ok);
        EXPECT_EQ(params.expected_out, out.str());
        EXPECT_EQ(params.expected_err, err.str());
    }

    INSTANTIATE_TEST_SUITE_P(
        InvalidOperations,
        ErrorTests,
        ::testing::Values(
            ErrorParams{ "hello", "", "Error: Numeric operand expected\n", "InvalidInitialNumber" },
            ErrorParams{ "10 + hello", "", "Error: Numeric operand expected\n", "InvalidOperand" },
            ErrorParams{ "10 unknown", "", "Error: Unknown token unknown\n", "UnknownOperation" },
            ErrorParams{ "10 l", "", "Error: Memory is empty\n", "LoadEmptyMemory" },
            ErrorParams{ "10 +", "", "Error: Numeric operand expected\n", "MissingOperand" },
            ErrorParams{ "10", "", "Error: Wrong input op \n", "MissingOperation" }
        ),
        ScenarioName
    );

    INSTANTIATE_TEST_SUITE_P(
        BoundaryErrors,
        ErrorTests,
        ::testing::Values(
            ErrorParams{ "", "", "Error: Numeric operand expected\n", "EmptyInput" },
            ErrorParams{ "   ", "", "Error: Numeric operand expected\n", "SpacesOnly" },
            ErrorParams{ "\n\t", "", "Error: Numeric operand expected\n", "NewlineAndTab" },
            ErrorParams{ "10 +   ", "", "Error: Numeric operand expected\n", "SpacesInsteadOfOperand" },
            ErrorParams{ "10 = unknown", "10\n", "Error: Unknown token unknown\n", "ErrorAfterPrinting" }
        ),
        ScenarioName
    );

}  // namespace