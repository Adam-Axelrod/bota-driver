#pragma once

// std
#include <memory>
#include <vector>

// yaml-cpp
#include <yaml-cpp/yaml.h>

// rokubimini
#include "rokubimini/configuration/Configuration.hpp"
#include "rokubimini/setup/Rokubimini.hpp"
#include <XmlRpc.h>
namespace rokubimini
{
namespace setup
{
/**
 * @class Setup
 *
 * @brief Class represting the setup loaded from a setup file.
 *
 */
class Setup
{
public:
  /**
   * @fn Setup()
   *
   * @brief Default constructor. Initializes the list by adding one Rokubimini Setup.
   *
   */
  Setup();
  virtual ~Setup() = default;

  /**
   * @fn std::shared_ptr<Rokubimini> createRokubimini() const
   *
   * @brief Creates a Rokubimini Setup instance.
   * @return The pointer to the newly created Rokubimini Setup instance.
   *
   */
  virtual std::shared_ptr<Rokubimini> createRokubimini() const;

  /**
   * @var std::vector<std::shared_ptr<Rokubimini>> rokubiminis_
   *
   * @brief The list with all the Rokubimini Setups.
   *
   */
  std::vector<std::shared_ptr<Rokubimini>> rokubiminis_;
  // std::vector<std::map<std::string,std::string>> rokubiminiSetups_;
  // ros::Nodehandle nh_;
};

using SetupPtr = std::shared_ptr<Setup>;

}  // namespace setup
}  // namespace rokubimini
