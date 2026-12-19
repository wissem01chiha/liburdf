#include "utility/string_utils.h"

#include <cstddef>
#include <cstdio>
#include <loguru/loguru.hpp>
#include <sstream>

bool str2array(const char* str, double* arr, size_t count) {
  if (!str || !arr) return false;
  std::istringstream stream(str);
  size_t index = 0;
  double val;
  while (index < count && (stream >> val)) {
    arr[index++] = val;
  }
  if (index != count) return false;
  stream >> std::ws;
  return stream.eof();
}

void str2double(const char* in, double& num_) {
  try {
    num_ = std::stod(in);
  } catch (const std::exception& e) {
    LOG_F(WARNING, "failed converting string to double: %s", e.what());
  }
}

void split(const std::string& str, std::vector<std::string>& split_result,
           const std::string& delimiter) {
  size_t start = 0;
  size_t end = 0;
  while ((end = str.find(delimiter, start)) != std::string::npos) {
    split_result.push_back(str.substr(start, end - start));
    start = end + delimiter.length();
  }
  split_result.push_back(str.substr(start));
}

int sscanf_w(const char* buffer, const char* format, char* out,
             [[maybe_unused]] size_t outSize) {
#ifdef _MSC_VER
  return sscanf_s(buffer, format, out, outSize);
#else
  return sscanf(buffer, format, out);
#endif
}
