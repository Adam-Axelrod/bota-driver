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
  RokubiminiManagerEthercat() = delete;
  RokubiminiManagerEthercat(
    const bool standalone,
    const bool installSignalHandler,
    const double timeStep = 0.01);

  virtual ~RokubiminiManagerEthercat() = default;

  RokubiminiEthercat* getRokubimini(const std::string& name) const;
  std::vector<RokubiminiEthercat*> getRokubiminis() const;

  RokubiminiEthercatBusManagerPtr getBusManager() { return busManagerPtr_; }
  void setBusManager(RokubiminiEthercatBusManagerPtr managerPtr) { busManagerPtr_ = managerPtr; }

  bool loadSetup(const std::string& setupFile = "");
  bool loadSetup(const std::string& setupFile, soem_interface::EthercatBusBase* bus);
  rokubimini::setup::SetupPtr createSetup() const;

  bool startup();
  bool update();
  void updateCommunicationManagerReadMessages();
  void updateProcessReadings();
  void updateSendStagedCommands();
  void updateCommunicationManagerWriteMessages();
  void shutdown();

  RokubiminiEthercat* createRokubimini() const;
  bool addRokubimini(RokubiminiEthercat* rokubimini);
  bool rokubiminiExists(const std::string& name) const;

private:
  bool loadSetup(const rokubimini::setup::SetupPtr& setup);
  bool loadSetup(const rokubimini::setup::SetupPtr& setup, soem_interface::EthercatBusBase* bus);

  bool updateWorkerCb(const any_worker::WorkerEvent& event);
  void requestShutdown();
  void handleSignal(const int signum);

  bool standalone_{true};
  std::shared_ptr<any_worker::Worker> updateWorker_{nullptr};
  double timeStep_{0.0};
  std::atomic<bool> isRunning_{false};
  std::atomic<bool> shutdownRequested_{false};

  std::vector<std::unique_ptr<RokubiminiEthercat>> rokubiminis_;
  RokubiminiEthercatBusManagerPtr busManagerPtr_{nullptr};

};

} // namespace ethercat
} // namespace rokubimini