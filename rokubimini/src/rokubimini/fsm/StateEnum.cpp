// rokubimini
#include "rokubimini/fsm/StateEnum.hpp"


namespace rokubimini {
namespace fsm {


#define ROKUBIMINI_STATE_ID_CALIBRATE             (0)
#define ROKUBIMINI_STATE_ID_DEVICE_MISSING        (1)
#define ROKUBIMINI_STATE_ID_ERROR                 (2)
#define ROKUBIMINI_STATE_ID_FATAL                 (3)
#define ROKUBIMINI_STATE_ID_OPERATIONAL           (4)
#define ROKUBIMINI_STATE_ID_NA                    (5)
#define ROKUBIMINI_STATE_ID_STANDBY               (6)

uint16_t stateEnumToId(const StateEnum stateEnum)
{
  if (stateEnum == StateEnum::Calibrate) {
    return ROKUBIMINI_STATE_ID_CALIBRATE;
  }
  if (stateEnum == StateEnum::DeviceMissing) {
    return ROKUBIMINI_STATE_ID_DEVICE_MISSING;
  }
  if (stateEnum == StateEnum::Error) {
    return ROKUBIMINI_STATE_ID_ERROR;
  }
  if (stateEnum == StateEnum::Fatal) {
    return ROKUBIMINI_STATE_ID_FATAL;
  }
  if (stateEnum == StateEnum::Operational) {
    return ROKUBIMINI_STATE_ID_OPERATIONAL;
  }
  if (stateEnum == StateEnum::Standby) {
    return ROKUBIMINI_STATE_ID_STANDBY;
  }
  return ROKUBIMINI_STATE_ID_NA;
}

StateEnum stateIdToEnum(uint16_t stateId)
{
  if (stateId == ROKUBIMINI_STATE_ID_CALIBRATE) {
    return StateEnum::Calibrate;
  }
  if (stateId == ROKUBIMINI_STATE_ID_DEVICE_MISSING) {
    return StateEnum::DeviceMissing;
  }
  if (stateId == ROKUBIMINI_STATE_ID_ERROR) {
    return StateEnum::Error;
  }
  if (stateId == ROKUBIMINI_STATE_ID_FATAL) {
    return StateEnum::Fatal;
  }
  if (stateId == ROKUBIMINI_STATE_ID_OPERATIONAL) {
    return StateEnum::Operational;
  }
  if (stateId == ROKUBIMINI_STATE_ID_STANDBY) {
    return StateEnum::Standby;
  }
  return StateEnum::NA;
}

std::string stateEnumToName(const StateEnum stateEnum)
{
  if (stateEnum == StateEnum::Calibrate) {
    return ROKUBIMINI_STATE_NAME_CALIBRATE;
  }
  if (stateEnum == StateEnum::DeviceMissing) {
    return ROKUBIMINI_STATE_NAME_DEVICE_MISSING;
  }
  if (stateEnum == StateEnum::Error) {
    return ROKUBIMINI_STATE_NAME_ERROR;
  }
  if (stateEnum == StateEnum::Fatal) {
    return ROKUBIMINI_STATE_NAME_FATAL;
  }
  if (stateEnum == StateEnum::Operational) {
    return ROKUBIMINI_STATE_NAME_OPERATIONAL;
  }
  if (stateEnum == StateEnum::Standby) {
    return ROKUBIMINI_STATE_NAME_STANDBY;
  }
  return ROKUBIMINI_STATE_NAME_NA;
}

StateEnum stateNameToEnum(const std::string& string)
{
  if (string == ROKUBIMINI_STATE_NAME_CALIBRATE) {
    return StateEnum::Calibrate;
  }
  if (string == ROKUBIMINI_STATE_NAME_DEVICE_MISSING) {
    return StateEnum::DeviceMissing;
  }
  if (string == ROKUBIMINI_STATE_NAME_ERROR) {
    return StateEnum::Error;
  }
  if (string == ROKUBIMINI_STATE_NAME_FATAL) {
    return StateEnum::Fatal;
  }
  if (string == ROKUBIMINI_STATE_NAME_OPERATIONAL) {
    return StateEnum::Operational;
  }
  if (string == ROKUBIMINI_STATE_NAME_STANDBY) {
    return StateEnum::Standby;
  }
  return StateEnum::NA;
}

std::ostream& operator<<(std::ostream& out, const StateEnum stateEnum)
{
  return out << stateEnumToName(stateEnum);
}


} // fsm
} // rokubimini
