#include "internal/box_parser.h"

#include <loguru/loguru.hpp>

#include "utility/string_utils.h"

BoxParser::BoxParser() { p_ = std::make_shared<Box>(); }

int BoxParser::parse(const tinyxml2::XMLElement* xml) {
  if (xml == nullptr) {
    LOG_F(ERROR, "BoxParser::parse() received null pointer");
    return -1;
  }

  const char* size_str = xml->Attribute("size");
  if (size_str) {
    double v[3];
    if (!str2array(size_str, v, (size_t)3)) {
      return -1;
    };
    p_ = std::make_shared<Box>(v[0], v[1], v[2]);
  }
  return 0;
}

bool BoxParser::isA(const char* name) const {
  return p_ ? p_->isA(name) : false;
}

const char* BoxParser::getTypename() const {
  return p_ ? p_->getTypename() : "unknown";
}

std::string BoxParser::toString() const {
  std::ostringstream os;
  os << "Parsed Box = [";
  os << p_->toString();
  os << "]";
  return os.str();
}

bool BoxParser::empty() const { return p_ == nullptr; }

void BoxParser::clear() {
  if (p_) {
    p_->clear();
  }
}

std::shared_ptr<Box> BoxParser::get() { return p_; }

BoxParser::~BoxParser() = default;
