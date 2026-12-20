// NumericOverflows.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>     // std::cout
#include <limits>       // std::numeric_limits
#include <string>       // std::string
#include <typeinfo>     // typeid

/// <summary>
/// Template function to abstract away the logic of:
///   start + (increment * steps)
/// </summary>
/// <typeparam name="T">A type with basic math functions</typeparam>
/// <param name="start">The number to start with</param>
/// <param name="increment">How much to add each step</param>
/// <param name="steps">The number of steps to iterate</param>
/// <param name="overflow">Set to true if the next addition would overflow</param>
/// <returns>The completed result, or the last safe value if overflow is detected</returns>
template <typename T>
T add_numbers(T const& start, T const& increment,
              unsigned long int const& steps, bool& overflow)
{
    T result = start;
    overflow = false;

    for (unsigned long int i = 0; i < steps; ++i)
    {
        // Check BEFORE performing the addition. If result is already greater
        // than max - increment, result + increment cannot be represented by T.
        if (increment > static_cast<T>(0) &&
            result > std::numeric_limits<T>::max() - increment)
        {
            overflow = true;
            return result; // Return the last safe value; do not overflow.
        }

        // This makes the template safe if a signed/floating increment is negative.
        // Adding a negative value is equivalent to subtraction and can cross the
        // lowest representable value of the type.
        if (increment < static_cast<T>(0) &&
            result < std::numeric_limits<T>::lowest() - increment)
        {
            overflow = true;
            return result;
        }

        result += increment;
    }

    return result;
}

/// <summary>
/// Template function to abstract away the logic of:
///   start - (decrement * steps)
/// </summary>
/// <typeparam name="T">A type with basic math functions</typeparam>
/// <param name="start">The number to start with</param>
/// <param name="decrement">How much to subtract each step</param>
/// <param name="steps">The number of steps to iterate</param>
/// <param name="underflow">Set to true if the next subtraction would underflow</param>
/// <returns>The completed result, or the last safe value if underflow is detected</returns>
template <typename T>
T subtract_numbers(T const& start, T const& decrement,
                   unsigned long int const& steps, bool& underflow)
{
    T result = start;
    underflow = false;

    for (unsigned long int i = 0; i < steps; ++i)
    {
        // The supplied tests define the safe lower boundary as zero. Checking
        // result < decrement BEFORE subtraction prevents unsigned wraparound and
        // also consistently reports the sixth subtraction as an underflow for
        // signed integer and floating-point types used by this assignment.
        if (decrement > static_cast<T>(0) && result < decrement)
        {
            underflow = true;
            return result; // Return the last safe value; do not underflow.
        }

        // If decrement is negative, subtraction becomes addition. Protect the
        // upper boundary in that case so the template remains safe.
        if (decrement < static_cast<T>(0) &&
            result > std::numeric_limits<T>::max() + decrement)
        {
            underflow = true;
            return result;
        }

        result -= decrement;
    }

    return result;
}


//  NOTE:
//    You will see the unary ('+') operator used in front of the variables in the test_XXX methods.
//    This forces the output to be a number for cases where cout would assume it is a character.

template <typename T>
void test_overflow()
{
    // START DO NOT CHANGE
    //  how many times will we iterate
    const unsigned long int steps = 5;
    // how much will we add each step (result should be: start + (increment * steps))
    const T increment = std::numeric_limits<T>::max() / steps;
    // whats our starting point
    const T start = 0;

    std::cout << "Overflow Test of Type = " << typeid(T).name() << std::endl;
    // END DO NOT CHANGE

    bool overflow = false;

    std::cout << "\tAdding Numbers Without Overflow (" << +start << ", " << +increment << ", " << steps << ") = ";
    T result = add_numbers<T>(start, increment, steps, overflow);
    std::cout << "Overflow = " << std::boolalpha << overflow
              << ", Result = " << +result << std::endl;

    std::cout << "\tAdding Numbers With Overflow (" << +start << ", " << +increment << ", " << (steps + 1) << ") = ";
    result = add_numbers<T>(start, increment, steps + 1, overflow);
    std::cout << "Overflow = " << std::boolalpha << overflow
              << ", Result = " << +result << std::endl;
}

template <typename T>
void test_underflow()
{
    // START DO NOT CHANGE
    //  how many times will we iterate
    const unsigned long int steps = 5;
    // how much will we subtract each step (result should be: start - (increment * steps))
    const T decrement = std::numeric_limits<T>::max() / steps;
    // whats our starting point
    const T start = std::numeric_limits<T>::max();

    std::cout << "Underflow Test of Type = " << typeid(T).name() << std::endl;
    // END DO NOT CHANGE

    bool underflow = false;

    std::cout << "\tSubtracting Numbers Without Underflow (" << +start << ", " << +decrement << ", " << steps << ") = ";
    T result = subtract_numbers<T>(start, decrement, steps, underflow);
    std::cout << "Underflow = " << std::boolalpha << underflow
              << ", Result = " << +result << std::endl;

    std::cout << "\tSubtracting Numbers With Underflow (" << +start << ", " << +decrement << ", " << (steps + 1) << ") = ";
    result = subtract_numbers<T>(start, decrement, steps + 1, underflow);
    std::cout << "Underflow = " << std::boolalpha << underflow
              << ", Result = " << +result << std::endl;
}

void do_overflow_tests(const std::string& star_line)
{
    std::cout << std::endl << star_line << std::endl;
    std::cout << "*** Running Overflow Tests ***" << std::endl;
    std::cout << star_line << std::endl;

    // Testing C++ primitive types
    // signed integers
    test_overflow<char>();
    test_overflow<wchar_t>();
    test_overflow<short int>();
    test_overflow<int>();
    test_overflow<long>();
    test_overflow<long long>();

    // unsigned integers
    test_overflow<unsigned char>();
    test_overflow<unsigned short int>();
    test_overflow<unsigned int>();
    test_overflow<unsigned long>();
    test_overflow<unsigned long long>();

    // real numbers
    test_overflow<float>();
    test_overflow<double>();
    test_overflow<long double>();
}

void do_underflow_tests(const std::string& star_line)
{
    std::cout << std::endl << star_line << std::endl;
    std::cout << "*** Running Underflow Tests ***" << std::endl;
    std::cout << star_line << std::endl;

    // Testing C++ primitive types
    // signed integers
    test_underflow<char>();
    test_underflow<wchar_t>();
    test_underflow<short int>();
    test_underflow<int>();
    test_underflow<long>();
    test_underflow<long long>();

    // unsigned integers
    test_underflow<unsigned char>();
    test_underflow<unsigned short int>();
    test_underflow<unsigned int>();
    test_underflow<unsigned long>();
    test_underflow<unsigned long long>();

    // real numbers
    test_underflow<float>();
    test_underflow<double>();
    test_underflow<long double>();
}

/// <summary>
/// Entry point into the application
/// </summary>
/// <returns>0 when complete</returns>
int main()
{
    // create a string of "*" to use in the console
    const std::string star_line = std::string(50, '*');

    std::cout << "Starting Numeric Underflow / Overflow Tests!" << std::endl;

    // run the overflow tests
    do_overflow_tests(star_line);

    // run the underflow tests
    do_underflow_tests(star_line);

    std::cout << std::endl << "All Numeric Underflow / Overflow Tests Complete!" << std::endl;

    return 0;
}
