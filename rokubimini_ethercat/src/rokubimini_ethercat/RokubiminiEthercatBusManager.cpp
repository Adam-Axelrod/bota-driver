
// #include <rokubimini_ethercat/setup/SetupEthercat.hpp>
// #include <rokubimini_ethercat/RokubiminiManagerEthercat.hpp>
// #include <rokubimini_manager/Manager.hpp>

#include <rokubimini_ethercat/RokubiminiEthercatBusManager.hpp>

namespace rokubimini
{
  namespace ethercat
  {

    bool RokubiminiEthercatBusManager::loadSetup(std::vector<std::shared_ptr<rokubimini::Rokubimini>> &rokubiminis) 
    {
      // assert(std::dynamic_pointer_cast<setup::SetupEthercat>(setup));

      // Loop through all Rokubiminis and create their buses.
      for (unsigned int i = 0; i < attachedRokubiminiSetups_.size(); i++)
      {
        const auto rokubiminiSetup = attachedRokubiminiSetups_[i];
        const auto rokubiminiEthercatSetup =
            std::dynamic_pointer_cast<setup::RokubiminiEthercat>(rokubiminiSetup);

        const std::string busName = rokubiminiEthercatSetup->ethercatBus_;
        if (busName.empty())
        {
          MELO_ERROR_STREAM("Rokubimini '" << rokubiminiSetup->name_ << "': The name of the bus is empty.");
          return false;
        }
        soem_interface::EthercatBusBase *bus;
        const auto &it = buses_.find(busName);
        if (it == buses_.end())
        {
          // Create a new bus.
          bus = new soem_interface::EthercatBusBase(busName);
          buses_.insert(std::make_pair(busName, std::unique_ptr<soem_interface::EthercatBusBase>(bus)));
        }
        else
        {
          // Take existing bus.
          bus = it->second.get();
        }

        // add only the rokubiminis of type RokubiminiEthercat in the Bus 
        for (const auto &rokubimini : rokubiminis)
        {
          if (rokubimini->getName() == rokubiminiEthercatSetup->name_)
          {
            auto rokubimini_ = (RokubiminiEthercat *) (rokubimini.get());
            if (!addRokubiminiToBus(rokubimini_, bus, rokubiminiEthercatSetup))
            {
              return false;
            }
          }
        }
        // const auto rokubimini = dynamic_cast<RokubiminiEthercat *>(rokubiminis[i].get());
        // std::dynamic_pointer_cast<rokubimini::ethercat::RokubiminiEthercat>(rokubiminis[i]);
      }

      return true;
    }

    bool RokubiminiEthercatBusManager::addRokubiminiToBus(
        RokubiminiEthercat *rokubimini,
        soem_interface::EthercatBusBase *bus,
        const std::shared_ptr<setup::RokubiminiEthercat> rokubiminiEthercatSetup) const
    {

      auto slave = std::make_shared<RokubiminiEthercatSlave>(
          rokubiminiEthercatSetup->name_, bus, rokubiminiEthercatSetup->ethercatAddress_, rokubiminiEthercatSetup->ethercatPdoTypeEnum_);

      if (!bus->addSlave(slave))
      {
        return false;
      }

      rokubimini->setSlavePointer(slave);
      return true;
    }

    void RokubiminiEthercatBusManager::doPreStartupActions()
    {
      setBussesPreOperational();
      // Sleep for some time to give the slave time to execute the pre-op cb
      soem_interface::threadSleep(0.5);
    }
    void RokubiminiEthercatBusManager::doPostStartupActions()
    {
      setBussesSafeOperational();
      setBussesOperational();
    }
    bool RokubiminiEthercatBusManager::addEthercatBus(soem_interface::EthercatBusBase *bus)
    {
      if (bus == nullptr)
      {
        MELO_ERROR_STREAM("[RokubiminiEthercatBusManager::addEthercatBus] bus is nullptr")
        return false;
      }

      std::lock_guard<std::recursive_mutex> lock(busMutex_);
      const auto &it = buses_.find(bus->getName());
      if (it == buses_.end())
      {
        buses_.insert(std::make_pair(bus->getName(), std::unique_ptr<soem_interface::EthercatBusBase>(bus)));
        return true;
      }
      else
      {
        return false;
      }
    }

    bool RokubiminiEthercatBusManager::addEthercatBus(std::unique_ptr<soem_interface::EthercatBusBase> bus)
    {
      if (bus == nullptr)
      {
        MELO_ERROR_STREAM("[RokubiminiEthercatBusManager::addEthercatBus] bus is nullptr")
        return false;
      }

      std::lock_guard<std::recursive_mutex> lock(busMutex_);
      const auto &it = buses_.find(bus->getName());
      if (it == buses_.end())
      {
        buses_.insert(std::make_pair(bus->getName(), std::move(bus)));
        return true;
      }
      else
      {
        return false;
      }
    }

    bool RokubiminiEthercatBusManager::startupAllBuses()
    {
      bool success = startupCommunication();
      setBussesOperational();
      return success;
    }

    void RokubiminiEthercatBusManager::setBussesOperational()
    {
      std::lock_guard<std::recursive_mutex> lock(busMutex_);
      // Only set the state but do not wait for it, since some devices (e.g. junctions) might not be able to reach it.
      for (auto &bus : buses_)
      {
        bus.second->setState(EC_STATE_OPERATIONAL);
      }
    }

    void RokubiminiEthercatBusManager::setBussesPreOperational()
    {
      std::lock_guard<std::recursive_mutex> lock(busMutex_);
      // Only set the state but do not wait for it, since some devices (e.g. junctions) might not be able to reach it.
      for (auto &bus : buses_)
      {
        bus.second->setState(EC_STATE_PRE_OP);
      }
    }

    void RokubiminiEthercatBusManager::setBussesSafeOperational()
    {
      std::lock_guard<std::recursive_mutex> lock(busMutex_);
      // Only set the state but do not wait for it, since some devices (e.g. junctions) might not be able to reach it.
      for (auto &bus : buses_)
      {
        bus.second->setState(EC_STATE_SAFE_OP);
      }
    }

    void RokubiminiEthercatBusManager::waitForState(
        const uint16_t state,
        const uint16_t slave,
        const std::string busName,
        const unsigned int maxRetries,
        const double retrySleep)
    {

      std::lock_guard<std::recursive_mutex> lock(busMutex_);
      if (busName.empty())
      {
        for (auto &bus : buses_)
        {
          bus.second->waitForState(state, slave, maxRetries, retrySleep);
        }
      }
      else
      {
        buses_.at(busName)->waitForState(state, slave, maxRetries, retrySleep);
      }
    }

    bool RokubiminiEthercatBusManager::startupCommunication()
    {
      std::lock_guard<std::recursive_mutex> lock(busMutex_);
      for (auto &bus : buses_)
      {
        if (!bus.second->startup())
        {
          MELO_ERROR_STREAM("Failed to startup bus '" << bus.first << "'.");
          return false;
        }
      }
      return true;
    }

    void RokubiminiEthercatBusManager::readAllBuses()
    {
      std::lock_guard<std::recursive_mutex> lock(busMutex_);
      for (auto &bus : buses_)
      {
        bus.second->updateRead();
      }
    }

    void RokubiminiEthercatBusManager::writeToAllBuses()
    {
      std::lock_guard<std::recursive_mutex> lock(busMutex_);
      for (auto &bus : buses_)
      {
        bus.second->updateWrite();
      }
    }

    void RokubiminiEthercatBusManager::shutdownAllBuses()
    {
      std::lock_guard<std::recursive_mutex> lock(busMutex_);
      for (auto &bus : buses_)
      {
        bus.second->shutdown();
      }
    }

    std::unique_ptr<EthercatBusBase> RokubiminiEthercatBusManager::extractBusByName(const std::string &name)
    {
      std::unique_ptr<EthercatBusBase> busOut = std::move(buses_.at(name));
      buses_.erase(name);
      return busOut;
    }

    RokubiminiEthercatBusManager::BusMap RokubiminiEthercatBusManager::extractBuses()
    {
      BusMap busMapOut;

      for (auto &bus : buses_)
      {
        busMapOut.insert(std::make_pair(bus.first, std::move(bus.second)));
      }

      buses_.clear();
      return busMapOut;
    }

  } // namespace ethercat
} // namespace rokubimini