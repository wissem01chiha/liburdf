#include "internal/mesh_parser.h"

#include <loguru/loguru.hpp>

#include "utility/string_utils.h"

MeshParser::MeshParser() { p_ = std::make_shared<Mesh>(); }

int MeshParser::parse(const tinyxml2::XMLElement* xml) {
  if (xml == nullptr) {
    LOG_F(ERROR, "MeshParser::parse() received null pointer");
    return -1;
  }

  const char* scale_str = xml->Attribute("scale");
  const char* mesh_str = xml->Attribute("filename");
  const char* color_str = xml->Attribute("color");

  double s[3] = {0.0, 0.0, 0.0};

  if (scale_str) {
    if (!str2array(scale_str, s, (size_t)3)) {
      return -1;
    };
    p_->setScale(s[0], s[1], s[2]);
  }

  if (mesh_str) {
    p_->setFilename(std::string(mesh_str));
  }

  if (color_str) {
    Color c_ = Color(std::string(color_str));
    p_->setColor(c_);
  }
  return 0;
}

bool MeshParser::isA(const char* name) const {
  return p_ ? p_->isA(name) : false;
}

const char* MeshParser::getTypename() const {
  return p_ ? p_->getTypename() : "unknown";
}

std::string MeshParser::toString() const {
  std::ostringstream os;
  os << "Parsed mesh = [";
  os << p_->toString();
  os << "]";
  return os.str();
}

bool MeshParser::empty() const { return p_ == nullptr; }

void MeshParser::clear() {
  if (p_) {
    p_->clear();
  }
}

std::shared_ptr<Mesh> MeshParser::get() { return p_; }

MeshParser::~MeshParser() = default;
