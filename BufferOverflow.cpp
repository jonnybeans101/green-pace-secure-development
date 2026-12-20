// BufferOverflow.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iomanip>
#include <iostream>
#include <limits>

int main()
{
  std::cout << "Buffer Overflow Example" << std::endl;

  // The account number must remain directly before the input buffer as required.
  const std::string account_number = "CharlieBrown42";
  char user_input[20];

  std::cout << "Enter a value: ";

  // ADDED: Limit the number of characters extracted into the 20-byte array.
  // std::setw(20) allows at most 19 user characters plus the terminating null character.
  std::cin >> std::setw(sizeof(user_input)) >> user_input;

  // ADDED: If more data remains on the same input line, the user attempted to enter
  // more characters than the buffer can safely store. Report the condition and
  // discard the rest of that line so it cannot affect later input operations.
  if (std::cin.peek() != '\n' && std::cin.peek() != EOF)
  {
    std::cout << "Error: Input was too long. Only 19 characters are allowed." << std::endl;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

  std::cout << "You entered: " << user_input << std::endl;
  std::cout << "Account Number = " << account_number << std::endl;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu
