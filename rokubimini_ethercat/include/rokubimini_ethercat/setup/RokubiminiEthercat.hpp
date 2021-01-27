#pragma once

// std
#include <cstdint>

// rokubimini
#include <rokubimini/setup/Rokubimini.hpp>

// rokubimini ethercat
#include "rokubimini_ethercat/PdoTypeEnum.hpp"

namespace rokubimini
{
namespace ethercat
{
namespace setup
{
using Rokubimini = rokubimini::setup::Rokubimini;

/**
 * @class RokubiminiEthercat
 *
 * @brief The Rokubimini RokubiminiEthercat Setup class.
 *
 * Inherits from the Rokubimini Setup class. It's used for
 * parsing a setup file and creating a Rokubimini Ethercat Setup
 * from it, by parsing specific ethercat attributes from the file
 * (ethercat bus, ethercat address, etc.).
 */

class RokubiminiEthercat : public rokubimini::setup::Rokubimini
{
public:
  /**
   * @fn RokubiminiEthercat()
   *
   * @brief Default constructor of a Rokubimini Ethercat Setup.
   *
   */

  RokubiminiEthercat() = default;
  ~RokubiminiEthercat() override = default;

  /**
   * @fn void load(const std::string& rokubiminiName, NodeHandlePtr nh)
   *
   * @brief Loads the sensor configuration from the parameter server
   *
   * @param rokubiminiName The name of the rokubimini to search in the parameter server.
   * @param nh The ROS NodeHandle to access the parameter server.
   */
  void load(const std::string& rokubiminiName, NodeHandlePtr nh) override;

  /**
   * @var std::string ethercatBus_
   *
   * @brief The ethercat bus name.
   */

  std::string ethercatBus_{ "eth0" };

  /**
   * @var uint32_t ethercatAddress_
   *
   * @brief The ethercat address.
   */

  uint32_t ethercatAddress_{ 1 };

  /**
   * @var PdoTypeEnum ethercatPdoTypeEnum_
   *
   * @brief The PDO type.
   */

  PdoTypeEnum ethercatPdoTypeEnum_{ PdoTypeEnum::A };
};

}  // namespace setup
}  // namespace ethercat
}  // namespace rokubimini
