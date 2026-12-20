// Exceptions.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <stdexcept>
#include <exception>

// Custom exception used by the application logic.
// Deriving from std::exception follows standard C++ exception-handling practices.
class CustomApplicationException : public std::exception
{
public:
    const char* what() const noexcept override
    {
        return "Custom application logic exception occurred.";
    }
};

bool do_even_more_custom_application_logic()
{
    std::cout << "Running Even More Custom Application Logic." << std::endl;

    // Throw a standard exception so the calling function can demonstrate
    // catching an exception derived from std::exception.
    throw std::runtime_error("Even more custom application logic failed.");

    // This return is unreachable after the exception, but is kept to match
    // the original function signature.
    return true;
}

void do_custom_application_logic()
{
    std::cout << "Running Custom Application Logic." << std::endl;

    // Catch std::exception around only the code that can throw the standard
    // exception. Display what() and then continue processing as required.
    try
    {
        if (do_even_more_custom_application_logic())
        {
            std::cout << "Even More Custom Application Logic Succeeded." << std::endl;
        }
    }
    catch (const std::exception& e)
    {
        std::cout << "Standard exception caught in do_custom_application_logic(): "
                  << e.what() << std::endl;
    }

    // Throw the custom exception so main() can catch it explicitly.
    std::cout << "Throwing custom application exception." << std::endl;
    throw CustomApplicationException();

    // This line is not reached because the custom exception transfers control
    // back to the matching handler in main().
    std::cout << "Leaving Custom Application Logic." << std::endl;
}

float divide(float num, float den)
{
    // Prevent a divide-by-zero operation by throwing a standard C++ exception.
    if (den == 0.0f)
    {
        throw std::domain_error("Cannot divide by zero.");
    }

    return (num / den);
}

void do_division() noexcept
{
    float numerator = 10.0f;
    float denominator = 0.0f;

    // Because this function is noexcept, the divide() exception must be caught
    // here. If it escaped this function, std::terminate() would be called.
    try
    {
        auto result = divide(numerator, denominator);
        std::cout << "divide(" << numerator << ", " << denominator << ") = "
                  << result << std::endl;
    }
    catch (const std::domain_error& e)
    {
        // Catch only the specific exception type thrown by divide().
        std::cout << "Division exception caught: " << e.what() << std::endl;
    }
}

int main()
{
    std::cout << "Exceptions Tests!" << std::endl;

    // Wrap the application's main processing in exception handlers. The most
    // specific handler must come first, followed by std::exception and then
    // the catch-all handler as a final safety net.
    try
    {
        do_division();
        do_custom_application_logic();
    }
    catch (const CustomApplicationException& e)
    {
        std::cout << "Custom exception caught in main(): " << e.what() << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cout << "Standard exception caught in main(): " << e.what() << std::endl;
    }
    catch (...)
    {
        std::cout << "An unknown, uncaught exception was caught in main()." << std::endl;
    }

    std::cout << "Program completed without crashing." << std::endl;
    return 0;
}
