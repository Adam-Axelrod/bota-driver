#pragma once

// std
#include <memory>
#include <mutex>

// rokubimini
#include <rokubimini_ethercat/soem_interface/EthercatBusBase.hpp>

#include <rokubimini/setup/Rokubimini.hpp>
#include <rokubimini/setup/Setup.hpp>

#include <rokubimini_ethercat/setup/RokubiminiEthercat.hpp>
// #include <rokubimini_ethercat/setup/SetupEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiEthercat.hpp>

#include <rokubimini_bus_manager/BusManager.hpp>
namespace rokubimini
{
namespace ethercat
{

class RokubiminiManager;
using namespace soem_interface;

class RokubiminiEthercatBusManager : public RokubiminiBusManager
{
public:
  using BusMap = std::unordered_map<std::string, std::unique_ptr<soem_interface::EthercatBusBase>>;

  RokubiminiEthercatBusManager() = default;
  virtual ~RokubiminiEthercatBusManager() = default;

  /**
   * @brief      Adds an ethercat bus to the manager. The manager takes
   *             ownership of the bus pointer
   *
   * @param      bus   Raw bus ptr
   *
   * @return     True if bus has been added successfully
   */
  bool addEthercatBus(soem_interface::EthercatBusBase *bus);

  /**
   * @brief      Adds an ethercat bus to the manager. The manager takes
   *             ownership of the bus pointer
   *
   * @param      bus   Unique bus ptr
   *
   * @return     True if bus has been added successfully
   */
  bool addEthercatBus(std::unique_ptr<soem_interface::EthercatBusBase> bus);

  /**
   * @brief      Starts up all busses and puts them in operational mode
   *
   * @return     True if successful
   */
  bool startupAllBuses();

  /**
   * @brief      Starts up all busses
   *
   * @return     True if successful
   */
  bool startupCommunication();

  /**
   * @brief      Sets all busses to safe operational state
   */
  void setBussesSafeOperational();

  /**
   * @brief      Sets all busses to pre operational state
   */
  void setBussesPreOperational();

  /**
   * @brief      Sets all busses to operational state
   */
  void setBussesOperational();

  /**
   * @brief      Waits for the slave to reach a state
   *
   * @param[in]  state       Ethercat state
   * @param[in]  slave       Slave address, 0 = all slaves
   * @param[in]  busName     The name of the bus
   * @param[in]  maxRetries  The maximum retries
   * @param[in]  retrySleep  The retry sleep
   */
  void waitForState(
      const uint16_t state,
      const uint16_t slave = 0,
      const std::string busName = "",
      const unsigned int maxRetries = 40,
      const double retrySleep = 0.001);

  /**
   * @brief      Calls update read on all busses
   */
  void readAllBuses();

  /**
   * @brief      Calls update write on all busses
   */
  void writeToAllBuses();

  /**
   * @brief      Calls shutdown on all busses
   */
  void shutdownAllBuses();

  /**
   * @brief      Returns a non owning bus pointer. The manager still manages all
   *             the buses
   *
   * @param[in]  name  The bus name
   *
   * @return     A shared_ptr to the bus.
   */
  soem_interface::EthercatBusBase *getBusByName(const std::string &name) const { return buses_.at(name).get(); }

  /**
   * @brief      Returns an owning bus pointer. The manager is now not managing
   *             this bus anymore
   *
   * @param[in]  name  The bus name
   *
   * @return     A unique_ptr to the bus.
   */
  std::unique_ptr<EthercatBusBase> extractBusByName(const std::string &name);

  /**
   * @brief      Extracts all buses from the manager. The manager is now not
   *             managing any buses anymore
   *
   * @return     Bus map
   */
  BusMap extractBuses();

  // using RokubiminiBusManager::loadSetup;
  bool loadSetup(std::vector<std::shared_ptr<rokubimini::Rokubimini>> &rokubiminis) override;

  using RokubiminiBusManager::addRokubiminiToBus;
  bool addRokubiminiToBus(
      RokubiminiEthercat *rokubimini,
      soem_interface::EthercatBusBase *bus,
      const std::shared_ptr<setup::RokubiminiEthercat> rokubiminiEthercatSetup) const;

  void doPreStartupActions();
  void doPostStartupActions();

protected:
  // Mutex prohibiting simultaneous access to EtherCAT bus manager.
  std::recursive_mutex busMutex_;
  BusMap buses_;
};

using RokubiminiEthercatBusManagerPtr = std::shared_ptr<RokubiminiEthercatBusManager>;

} // namespace ethercat
} // namespace rokubimini