#pragma once

// std
#include <memory>
#include <string>

// rokubimini
#include "rokubimini/configuration/Configuration.hpp"
#include <ros/node_handle.h>

namespace rokubimini
{
namespace setup
{
/**
 * @class Rokubimini
 *
 * @brief Class represting an abstract Rokubimini Setup.
 * It's used for holding all the setup info relevant to a Rokubimini.
 *
 */
class Rokubimini
{
public:
  using NodeHandlePtr = std::shared_ptr<ros::NodeHandle>;
  /**
   * @fn Setup()
   *
   * @brief Default constructor.
   *
   */
  Rokubimini() = default;
  virtual ~Rokubimini() = default;

  /**
   * @fn virtual void load(const std::string& rokubiminiName, NodeHandlePtr nh)
   *
   * @brief Loads the sensor configuration from the parameter server
   *
   * @param rokubiminiName The name of the rokubimini to search in the parameter server.
   * @param nh The ROS NodeHandle to access the parameter server.
   */
  virtual void load(const std::string& rokubiminiName, NodeHandlePtr nh);

public:
  /**
   * @var std::string name_
   *
   * @brief The name of the Rokubimini Setup.
   *
   */
  std::string name_{ "rokubimini" };

  /**
   * @var std::uint32_t productCode_
   *
   * @brief The product code of the Rokubimini Setup.
   *
   */
  std::uint32_t productCode_{ 0 };

  /**
   * @var configuration::Configuration configuration_
   *
   * @brief The configuration of the Rokubimini Setup.
   *
   */
  configuration::Configuration configuration_;
};

}  // namespace setup
}  // namespace rokubimini
