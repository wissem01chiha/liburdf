#include "internal/joint_parser.h"

#include <loguru/loguru.hpp>

#include "utility/string_utils.h"

JointParser::JointParser() { p_ = std::make_shared<Joint>(); }

int JointParser::parse(const tinyxml2::XMLElement* xml) {
  if (xml == nullptr) {
    LOG_F(ERROR, "JointParser::parse() received null pointer");
    return -1;
  }
  p_ = std::make_shared<Joint>();
  const char* name_ = ParserBase<Joint>::getNameOf(xml);
  p_->setName(std::string(name_));
  const tinyxml2::XMLElement* axis_xml = xml->FirstChildElement("axis");
  if (axis_xml) {
    const char* axis_str = axis_xml->Attribute("xyz");
    if (axis_str) {
      double v[3];
      if (!str2array(axis_str, v, (size_t)3)) {
        return -1;
      };
      p_->setAxis(v[0], v[1], v[2]);
    }
  }
  const char* type_str = xml->Attribute("type");
  if (type_str) {
    p_->setType(type_str);
  }
  const tinyxml2::XMLElement* parent_xml = xml->FirstChildElement("parent");
  while (parent_xml) {
    const char* parent_str = parent_xml->Attribute("link");

    if (parent_str) {
      if (!p_->isParent(parent_str)) {
        p_->pushBackParent(std::string(parent_str));
      }
    }
    parent_xml = parent_xml->NextSiblingElement("parent");
  }

  const tinyxml2::XMLElement* child_xml = xml->FirstChildElement("child");
  while (child_xml) {
    const char* child_str = child_xml->Attribute("link");
    if (child_str) {
      if (!p_->isChild(child_str)) {
        p_->pushBackChild(std::string(child_str));
      }
    }
    child_xml = child_xml->NextSiblingElement("child");
  }

  const tinyxml2::XMLElement* origin_xml = xml->FirstChildElement("origin");
  while (origin_xml) {
    PoseParser op;
    int pos = op.parse(origin_xml);
    if (pos) return pos;
    const auto o = op.get();
    p_->pushBackTransform(o);

    const char* ref_str = origin_xml->Attribute("parent");
    if (!ref_str) {
      break;
    } else {
      if (!p_->isParent(ref_str)) {
        LOG_F(ERROR,
              "specified parent '%s' in origin of joint '%s' does not match "
              "any known parent links.",
              ref_str, p_->getName().c_str());
        break;
      }
    }
    origin_xml = origin_xml->NextSiblingElement("origin");
  }

  const tinyxml2::XMLElement* calibration_xml =
      xml->FirstChildElement("calibration");
  if (calibration_xml) {
    PropertyParser<double> calibration_parser;
    int cs = calibration_parser.parse(calibration_xml);
    if (cs) return cs;
    const auto data = calibration_parser.get();
    std::shared_ptr<JointCalibration> jc = std::make_shared<JointCalibration>();
    jc->setFalling((*data)["falling"]);
    jc->setRising((*data)["rising"]);
    jc->setReferencePosition((*data)["reference_position"]);
    p_->setCalibration(jc);
  }

  const tinyxml2::XMLElement* limit_xml = xml->FirstChildElement("limit");
  if (limit_xml) {
    PropertyParser<double> limit_parser;
    int lps = limit_parser.parse(limit_xml);
    if (lps) return lps;
    const auto data = limit_parser.get();
    std::shared_ptr<JointLimits> jl = std::make_shared<JointLimits>();
    jl->setEffort((*data)["effort"]);
    jl->setVelocity((*data)["velocity"]);
    jl->setUpper((*data)["upper"]);
    jl->setLower((*data)["lower"]);
    p_->setLimits(std::move(jl));
  }

  const tinyxml2::XMLElement* dynamics_xml = xml->FirstChildElement("dynamics");
  if (dynamics_xml) {
    PropertyParser<double> dynamics_parser;
    int dps = dynamics_parser.parse(dynamics_xml);
    if (dps) return dps;
    const auto data = dynamics_parser.get();
    std::shared_ptr<JointDynamics> jd = std::make_shared<JointDynamics>();
    jd->setDamping((*data)["damping"]);
    jd->setFriction((*data)["friction"]);
    jd->setInertia((*data)["inertia"]);
    p_->setDynamics(std::move(jd));
  }
  const tinyxml2::XMLElement* mimic_xml = xml->FirstChildElement("mimic");
  if (mimic_xml) {
    PropertyParser<double> mimic_parser;
    int mps = mimic_parser.parse(mimic_xml);
    if (mps) return mps;
    const auto data = mimic_parser.get();
    std::shared_ptr<JointMimic> jm = std::make_shared<JointMimic>();
    jm->setMultiplier((*data)["multiplier"]);
    jm->setOffset((*data)["offset"]);

    PropertyParser<std::string> str_mimic_parser;
    int smp = str_mimic_parser.parse(mimic_xml);
    if (smp) return smp;
    const auto data_str = str_mimic_parser.get();
    jm->setName((*data_str)["joint"]);
    p_->setMimic(std::move(jm));
  }

  const tinyxml2::XMLElement* safety_xml =
      xml->FirstChildElement("safety_controller");
  if (safety_xml) {
    PropertyParser<double> safety_parser;
    int sps = safety_parser.parse(safety_xml);
    if (sps) return sps;
    const auto data = safety_parser.get();
    std::shared_ptr<JointSafety> js = std::make_shared<JointSafety>();
    js->setSoftUpperLimit((*data)["soft_upper_limit"]);
    js->setSoftLowerLimit((*data)["soft_lower_limit"]);
    js->setKPosition((*data)["k_position"]);
    js->setKVelocity((*data)["k_velocity"]);
    p_->setSafety(std::move(js));
  }
  return 0;
}

const char* JointParser::getTypename() const {
  return p_ ? p_->getTypename() : "unknown";
}

std::shared_ptr<Joint> JointParser::get() { return p_; }

void JointParser::clear() {
  if (p_) {
    p_->clear();
  }
}

bool JointParser::empty() const { return p_ ? p_->empty() : true; }

std::string JointParser::toString() const {
  std::ostringstream os;
  os << "Parsed Joint = [";
  os << p_->toString();
  os << "]";
  return os.str();
}

bool JointParser::isA(const char* name) const {
  return p_ ? p_->isA(name) : false;
}
JointParser::~JointParser() {};
