// anydrive
#include "rokubimini/Statusword.hpp"


namespace anydrive {


Statusword::Data::Data() {}

Statusword::Data::Data(const uint32_t data)
: all_(data) {}

bool Statusword::Data::operator==(const Data& other)
{
  return all_ == other.all_;
}

bool Statusword::Data::operator!=(const Data& other)
{
  return !(*this == other);
}


Statusword::Statusword() {}

Statusword::Statusword(const Statusword& statusword)
: stamp_(statusword.getStamp()),
  data_(statusword.getData()) {}

Statusword::Statusword(uint32_t data)
{
  setData(data);
}

Statusword::~Statusword() {}

Statusword& Statusword::operator=(const Statusword& statusword)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  stamp_ = statusword.getStamp();
  data_ = statusword.getData();
  return *this;
}

bool Statusword::isEmpty() const
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return stamp_ == TimePoint();
}

double Statusword::getAge() const
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  const Duration age = std::chrono::system_clock::now() - stamp_;
  return age.count();
}

Statusword::TimePoint Statusword::getStamp() const
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return stamp_;
}

void Statusword::setData(const uint32_t data)
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  stamp_ = std::chrono::system_clock::now();
  data_ = Data(data);
}

uint32_t Statusword::getData() const
{
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.all_;
}

// fsm::StateEnum Statusword::getStateEnum() const
// {
//   std::lock_guard<std::recursive_mutex> lock(mutex_);
//   return fsm::stateIdToEnum(data_.bits_.stateId_);
// }

// void Statusword::setStateEnum(const fsm::StateEnum stateEnum)
// {
//   std::lock_guard<std::recursive_mutex> lock(mutex_);
//   stamp_ = std::chrono::system_clock::now();
//   data_.bits_.stateId_ = fsm::stateEnumToId(stateEnum);
// }

// mode::ModeEnum Statusword::getModeEnum() const
// {
//   std::lock_guard<std::recursive_mutex> lock(mutex_);
//   return mode::modeIdToEnum(data_.bits_.modeId_);
// }

// void Statusword::setModeEnum(const mode::ModeEnum modeEnum)
// {
//   std::lock_guard<std::recursive_mutex> lock(mutex_);
//   stamp_ = std::chrono::system_clock::now();
//   data_.bits_.modeId_ = mode::modeEnumToId(modeEnum);
// }

void Statusword::getMessages(
    std::vector<std::string>& infos,
    std::vector<std::string>& warnings,
    std::vector<std::string>& errors,
    std::vector<std::string>& fatals) const
{
  Statusword previousStatusword;
  return getMessagesDiff(previousStatusword, infos, warnings, errors, fatals);
}

void Statusword::getMessagesDiff(
    Statusword& previousStatusword,
    std::vector<std::string>& infos,
    std::vector<std::string>& warnings,
    std::vector<std::string>& errors,
    std::vector<std::string>& fatals) const
{
  // Warnings.
  if (!previousStatusword.hasWarningOvertemperature() && hasWarningOvertemperature()) {
    warnings.push_back("Warning: High temperature in Rokubimini Sensor");
  }
  else if (previousStatusword.hasWarningOvertemperature() && !hasWarningOvertemperature()) {
    infos.push_back("Warning disappeared: High temperature in Rokubimini Sensor");
  }
  if (!previousStatusword.hasWarningIsBusy() && hasWarningIsBusy()) {
    warnings.push_back("Warning: Rokubimini Sensor is busy calibrating");
  }
  else if (previousStatusword.hasWarningIsBusy() && !hasWarningIsBusy()) {
    infos.push_back("Warning disappeared: Rokubimini Sensor is not busy anymore");
  }
  if (!previousStatusword.hasWarningAdc1OutOfSafeRange() && hasWarningAdc1OutOfSafeRange()) {
    warnings.push_back("Warning: ADC1 is out of safe range");
  }
  else if (previousStatusword.hasWarningAdc1OutOfSafeRange() && !hasWarningAdc1OutOfSafeRange()) {
    infos.push_back("Warning disappeared: ADC1 is out of safe range");
  }
  if (!previousStatusword.hasWarningAdc2OutOfSafeRange() && hasWarningAdc2OutOfSafeRange()) {
    warnings.push_back("Warning: ADC2 is out of safe range");
  }
  else if (previousStatusword.hasWarningAdc2OutOfSafeRange() && !hasWarningAdc2OutOfSafeRange()) {
    infos.push_back("Warning disappeared: ADC2 is out of safe range");
  }
  if (!previousStatusword.hasWarningAdc3OutOfSafeRange() && hasWarningAdc3OutOfSafeRange()) {
    warnings.push_back("Warning: ADC3 is out of safe range");
  }
  else if (previousStatusword.hasWarningAdc3OutOfSafeRange() && !hasWarningAdc3OutOfSafeRange()) {
    infos.push_back("Warning disappeared: ADC3 is out of safe range");
  }
  if (!previousStatusword.hasWarningAdc4OutOfSafeRange() && hasWarningAdc4OutOfSafeRange()) {
    warnings.push_back("Warning: ADC4 is out of safe range");
  }
  else if (previousStatusword.hasWarningAdc4OutOfSafeRange() && !hasWarningAdc4OutOfSafeRange()) {
    infos.push_back("Warning disappeared: ADC4 is out of safe range");
  }
  if (!previousStatusword.hasWarningAdc5OutOfSafeRange() && hasWarningAdc5OutOfSafeRange()) {
    warnings.push_back("Warning: ADC5 is out of safe range");
  }
  else if (previousStatusword.hasWarningAdc5OutOfSafeRange() && !hasWarningAdc5OutOfSafeRange()) {
    infos.push_back("Warning disappeared: ADC5 is out of safe range");
  }
  if (!previousStatusword.hasWarningAdc6OutOfSafeRange() && hasWarningAdc6OutOfSafeRange()) {
    warnings.push_back("Warning: ADC6 is out of safe range");
  }
  else if (previousStatusword.hasWarningAdc6OutOfSafeRange() && !hasWarningAdc6OutOfSafeRange()) {
    infos.push_back("Warning disappeared: ADC6 is out of safe range");
  }

  // Errors.
  if (!previousStatusword.hasErrorOvertemperature() && hasErrorOvertemperature()) {
    errors.push_back("Error: Over temperature.");
  }
  else if (previousStatusword.hasErrorOvertemperature() && !hasErrorOvertemperature()) {
    infos.push_back("Error disappeared: Over temperature.");
  }
  if (!previousStatusword.hasErrorADCSaturated() && hasErrorADCSaturated()) {
    errors.push_back("Error: ADC has saturated.");
  }
  else if (previousStatusword.hasErrorADCSaturated() && !hasErrorADCSaturated()) {
    infos.push_back("Error disappeared: ADC has saturated.");
  }
  if (!previousStatusword.hasErrorSensingRangeExceeded() && hasErrorSensingRangeExceeded()) {
    errors.push_back("Error: Sensing range exceeded.");
  }
  else if (previousStatusword.hasErrorSensingRangeExceeded() && !hasErrorSensingRangeExceeded()) {
    infos.push_back("Error disappeared: Sensing range exceeded.");
  }

  // Fatals.
  if (!previousStatusword.hasFatalOvertemperature() && hasFatalOvertemperature()) {
    fatals.push_back("Fatal: Overtemperature.");
  }
  else if (previousStatusword.hasFatalOvertemperature() && !hasFatalOvertemperature()) {
    infos.push_back("Fatal disappeared: Overtemperature");
  }
  if (!previousStatusword.hasFatalSupplyVoltage() && hasFatalSupplyVoltage()) {
    fatals.push_back("Fatal: Supply voltage exceeds limits.");
  }
  else if (previousStatusword.hasFatalSupplyVoltage() && !hasFatalSupplyVoltage()) {
    infos.push_back("Fatal disappeared: Supply voltage exceeds limits");
  }

}

bool Statusword::hasFatalOvertemperature() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.fatalOverTemperature_;
}

bool Statusword::hasWarningOvertemperature() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.warningOvertemperature_;
}

bool Statusword::hasErrorOvertemperature() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.errorOvertemperature_;
}

bool Statusword::hasFatalSupplyVoltage() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.fatalSupplyVoltage_;
}

bool Statusword::hasWarningIsBusy() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.warningIsBusy_;
}

bool Statusword::hasErrorADCSaturated() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.errorADCSaturated_;
}

bool Statusword::hasErrorSensingRangeExceeded() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.errorSensingRangeExceeded_;
}

bool Statusword::hasWarningAdc1OutOfSafeRange() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.warningAdc1OutOfSafeRange_;
}

bool Statusword::hasWarningAdc2OutOfSafeRange() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.warningAdc2OutOfSafeRange_;
}

bool Statusword::hasWarningAdc3OutOfSafeRange() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.warningAdc3OutOfSafeRange_;
}

bool Statusword::hasWarningAdc4OutOfSafeRange() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.warningAdc4OutOfSafeRange_;
}

bool Statusword::hasWarningAdc5OutOfSafeRange() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.warningAdc5OutOfSafeRange_;
}

bool Statusword::hasWarningAdc6OutOfSafeRange() const {
  std::lock_guard<std::recursive_mutex> lock(mutex_);
  return data_.bits_.warningAdc6OutOfSafeRange_;
}



std::ostream& operator<<(std::ostream& os, const Statusword& statusword)
{
  for (uint32_t i = 8*sizeof(uint32_t); i > uint32_t(0); i--)
    os << ((statusword.getData() & (uint32_t(1) << (i - uint32_t(1)))) ? "1" : "0");
  return os;
}


} // anydrive
