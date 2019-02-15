#pragma once

#include <vector>

#include <rokubimini/setup/Setup.hpp>
#include <rokubimini_ethercat/RokubiminiEthercat.hpp>

#include <rokubimini_ethercat/RokubiminiEthercatBusManager.hpp>


namespace rokubimini {
namespace ethercat {

class RokubiminiManagerEthercat {
public:
  RokubiminiManagerEthercat() = default;
  virtual ~RokubiminiManagerEthercat() = default;

  RokubiminiEthercat* getRokubimini(const std::string& name) const;

  const RokubiminiEthercatBusManagerPtr getBusManager() const { return busManagerPtr_; }
  void setBusManager(RokubiminiEthercatBusManagerPtr managerPtr) { busManagerPtr_ = managerPtr; }

  bool loadSetup(const std::string& setupFile = "");
  setup::SetupPtr createSetup() const;

  bool loadSetup(const setup::SetupPtr& setup);

  bool startup();
  bool update();
  void updateCommunicationManagerReadMessages();
  void updateProcessReadings();
  void updateSendStagedCommands();
  void updateCommunicationManagerWriteMessages();
  void shutdown();

  RokubiminiEthercatPtr createRokubimini() const;

private:
  std::vector<std::unique_ptr<RokubiminiEthercat>> rokubiminis_;
  RokubiminiEthercatBusManagerPtr busManagerPtr_;

};

} // namespace ethercat
} // namespace rokubimini