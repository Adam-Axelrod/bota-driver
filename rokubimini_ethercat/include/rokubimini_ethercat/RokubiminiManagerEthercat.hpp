#pragma once

#include <vector>
#include <mutex>

#include <any_worker/Worker.hpp>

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
  std::vector<Rokubimini*> getRokubiminis() const;

  const RokubiminiEthercatBusManagerPtr getBusManager() const { return busManagerPtr_; }
  void setBusManager(RokubiminiEthercatBusManagerPtr managerPtr) { busManagerPtr_ = managerPtr; }

  bool loadSetup(const std::string& setupFile = "");
  rokubimini::setup::SetupPtr createSetup() const;

  bool loadSetup(const rokubimini::setup::SetupPtr& setup);

  bool startup();
  bool update();
  void updateCommunicationManagerReadMessages();
  void updateProcessReadings();
  void updateSendStagedCommands();
  void updateCommunicationManagerWriteMessages();
  void shutdown();

  RokubiminiEthercat* createRokubimini() const;
  bool addRokubimini(Rokubimini* rokubimini);
  bool rokubiminiExists(const std::string& name) const;

private:
  bool updateWorkerCb(const any_worker::WorkerEvent& event);

  bool standalone_ = true;
  std::shared_ptr<any_worker::Worker> updateWorker_;
  double timeStep_ = 0.0;
  mutable std::recursive_mutex isRunningMutex_;
  bool isRunning_ = false;

  std::vector<std::unique_ptr<Rokubimini>> rokubiminis_;
  RokubiminiEthercatBusManagerPtr busManagerPtr_;

};

} // namespace ethercat
} // namespace rokubimini