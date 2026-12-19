#ifndef INCLUDE_URDF_UTILITY_STRING_UTILS_H_
#define INCLUDE_URDF_UTILITY_STRING_UTILS_H_

// Copyright 2024-2026 Wissem CHIHA

#include <string>
#include <vector>

/**
 * @brief Constructs an array of double values from a space-separated string.
 * @param str_ The input string containing space-separated numeric values.
 * @param arr Pointer to the output array where values will be stored.
 * @param count number of elements to be parsed by the function
 * @example "1.0 2.3 1.1" -> [1.0, 2.3, 1.1]
 * @return bool if conversion is sucessfull and false otherwise
 */
bool str2array(const char* str, double* arr, size_t count);

/**
 * @brief Converts a string to a double value in a locale-safe manner.
 */
void str2double(const char* in, double& num_);

/**
 * @brief Splits a string by a delimiter into a vector of strings.
 * @param str The input string to split.
 * @param split_result Vector to store the resulting substrings.
 * @param delimiter The delimiter used for splitting the string.
 */
void split(const std::string& str, std::vector<std::string>& split_result,
           const std::string& delimiter);
/**
 * @brief A Wrapper for sscanf with redirection to platform-specific
 * implementations.
 * @param buffer The input string to parse.
 * @param format The format string for parsing.
 * @param ... Additional arguments to store the parsed values.
 */
int sscanf_w(const char* buffer, const char* format, char* out,
             [[maybe_unused]] size_t outSize);

#endif  // INCLUDE_URDF_UTILITY_STRING_UTILS_H_
