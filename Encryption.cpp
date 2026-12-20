// Encryption.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <cassert>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <ctime>

/// <summary>
/// Encrypt or decrypt a source string using the provided key.
/// XOR is reversible, so the same function is used for both operations.
/// </summary>
/// <param name="source">Input string to process</param>
/// <param name="key">Key to use in encryption / decryption</param>
/// <returns>Transformed string</returns>
std::string encrypt_decrypt(const std::string& source, const std::string& key)
{
  // Store lengths once rather than recalculating them inside the loop.
  const auto key_length = key.length();
  const auto source_length = source.length();

  // Validate required input.
  assert(key_length > 0);
  assert(source_length > 0);

  std::string output = source;

  // XOR each source character with a character from the key.
  // The modulo operator causes the key to repeat when the source is longer.
  for (size_t i = 0; i < source_length; ++i)
  {
    output[i] = source[i] ^ key[i % key_length];
  }

  // Encryption/decryption should not change the number of bytes.
  assert(output.length() == source_length);

  return output;
}

std::string read_file(const std::string& filename)
{
  // Open in binary mode so every byte is preserved exactly.
  std::ifstream input_file(filename, std::ios::binary);
  if (!input_file)
  {
    std::cerr << "Error: Unable to open input file: " << filename << std::endl;
    return "";
  }

  // Read the entire file into a string, including line breaks.
  std::ostringstream buffer;
  buffer << input_file.rdbuf();
  return buffer.str();
}

std::string get_student_name(const std::string& string_data)
{
  std::string student_name;

  // Find the first newline.
  size_t pos = string_data.find('\n');
  if (pos != std::string::npos)
  {
    student_name = string_data.substr(0, pos);

    // Remove a carriage return when reading a Windows CRLF file.
    if (!student_name.empty() && student_name.back() == '\r')
    {
      student_name.pop_back();
    }
  }

  return student_name;
}

void save_data_file(const std::string& filename, const std::string& student_name, const std::string& key, const std::string& data)
{
  // Open in binary mode so encrypted bytes are written without modification.
  std::ofstream output_file(filename, std::ios::binary);
  if (!output_file)
  {
    std::cerr << "Error: Unable to create output file: " << filename << std::endl;
    return;
  }

  // Generate the required yyyy-mm-dd date string.
  std::time_t current_time = std::time(nullptr);
  std::tm local_time{};
#ifdef _WIN32
  localtime_s(&local_time, &current_time);
#else
  localtime_r(&current_time, &local_time);
#endif

  // Required file format:
  // Line 1: student name
  // Line 2: timestamp (yyyy-mm-dd)
  // Line 3: key used
  // Line 4+: data
  output_file << student_name << '\n';
  output_file << std::put_time(&local_time, "%Y-%m-%d") << '\n';
  output_file << key << '\n';
  output_file.write(data.data(), static_cast<std::streamsize>(data.size()));
}

int main()
{
  std::cout << "Encyption Decryption Test!" << std::endl;

  // Input file format:
  // Line 1: <student's name>
  // Line 2: <Lorem Ipsum Generator website used>
  // Lines 3+: <Lorem ipsum generated with 3 paragraphs>

  const std::string file_name = "inputdatafile.txt";
  const std::string encrypted_file_name = "encrypteddatafile.txt";
  const std::string decrypted_file_name = "decrytpteddatafile.txt";
  const std::string source_string = read_file(file_name);
  const std::string key = "password";

  if (source_string.empty())
  {
    std::cerr << "No source data was loaded. Program stopped." << std::endl;
    return 1;
  }

  // Get the student name from the data file.
  const std::string student_name = get_student_name(source_string);

  // Encrypt source_string with key.
  const std::string encrypted_string = encrypt_decrypt(source_string, key);

  // Save encrypted_string to file.
  save_data_file(encrypted_file_name, student_name, key, encrypted_string);

  // Decrypt encrypted_string with the same key.
  const std::string decrypted_string = encrypt_decrypt(encrypted_string, key);

  // Save decrypted_string to file.
  save_data_file(decrypted_file_name, student_name, key, decrypted_string);

  std::cout << "Read File: " << file_name << " - Encrypted To: " << encrypted_file_name
            << " - Decrypted To: " << decrypted_file_name << std::endl;

  return 0;
}
