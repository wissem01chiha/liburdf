#include "internal/pose_parser.h"

#include <loguru/loguru.hpp>

#include "utility/string_utils.h"

PoseParser::PoseParser() { this->p_ = std::make_shared<Pose>(); }

std::string PoseParser::toString() const {
  std::ostringstream os;
  os << "Parsed Pose = [";
  os << p_->toString();
  os << "]";
  return os.str();
}

bool PoseParser::empty() const { return false; }

void PoseParser::clear() {
  if (p_) {
    p_->clear();
  }
}

const char* PoseParser::getTypename() const { return "pose"; }

bool PoseParser::isA(const char* name) const {
  return p_ ? p_->isA(name) : false;
}

int PoseParser::parse(const tinyxml2::XMLElement* xml) {
  if (xml == nullptr) {
    LOG_F(ERROR, "PoseParser::parse() received null pointer");
    return -1;
  }

  const char* xyz_str = xml->Attribute("xyz");
  const char* rpy_str = xml->Attribute("rpy");

  if (xyz_str) {
    double v[3];
    if (!str2array(xyz_str, v, (size_t)3)) {
      return -1;
    };
    p_->setPosition(v[0], v[1], v[2]);
  }

  if (rpy_str) {
    double r[3];
    if (!str2array(rpy_str, r, (size_t)3)) {
      return -1;
    };
    p_->setRotation(r[0], r[1], r[2]);
  }
  return 0;
}

std::shared_ptr<Pose> PoseParser::get() { return p_; }
