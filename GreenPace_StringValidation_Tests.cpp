// Visual Studio C++ Unit Test Framework (CppUnitTest.h)
#include "CppUnitTest.h"
#include <string>
#include <stdexcept>
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
namespace GreenPaceTests {
std::string ValidateName(const std::string& input) {
    if (input.size() > 7) throw std::length_error("name is too long");
    return input;
}
TEST_CLASS(StringCorrectnessTests) {
public:
 TEST_METHOD(ValidShortName) { Assert::AreEqual(std::string("Ana"), ValidateName("Ana")); }
 TEST_METHOD(ValidAtMaximumLength) { Assert::AreEqual(std::string("1234567"), ValidateName("1234567")); }
 TEST_METHOD(RejectEightCharacters) { Assert::ExpectException<std::length_error>([] { ValidateName("12345678"); }); }
 TEST_METHOD(RejectVeryLongInput) { Assert::ExpectException<std::length_error>([] { ValidateName(std::string(1000, 'X')); }); }
 TEST_METHOD(AllowEmptyInputUnderLengthPolicy) { Assert::AreEqual(std::string(""), ValidateName("")); }
}; }
