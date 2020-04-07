#pragma once

#include <vector>
#include <mutex>
#include <unordered_map>
#include <any_worker/Worker.hpp>

#include <rokubimini/setup/Setup.hpp>
#include <rokubimini/setup/Rokubimini.hpp>

#include <rokubimini/Rokubimini.hpp>
#include <rokubimini_bus_manager/BusManager.hpp>

#ifndef MANAGER_HPP
#define MANAGER_HPP
namespace rokubimini {

class BaseManager {
  public:
    BaseManager() {};

    virtual ~BaseManager() = default;
    virtual bool loadSetup(const std::string& setupFile = "") = 0;
    virtual bool startup() = 0;
    virtual bool update() = 0;
    virtual void shutdown() = 0;
};


class RokubiminiManager : public BaseManager {
public:
  RokubiminiManager() = delete;
  RokubiminiManager(
    const bool standalone,
    const bool installSignalHandler,
    const double timeStep = 0.01);

  virtual ~RokubiminiManager() = default;
  Rokubimini* getRokubimini(const std::string& name) const;
  std::vector<Rokubimini*> getRokubiminis() const;

  bool loadSetup(const std::string& setupFile = "");

  bool startup();
  bool update();
  void shutdown();
  void updateProcessReadings();
  void updateSendStagedCommands();
  void updateCommunicationManagerWriteMessages();
  void updateCommunicationManagerReadMessages();
protected:
  bool addRokubimini(Rokubimini* rokubimini);
  bool rokubiminiExists(const std::string& name) const;
  bool updateWorkerCb(const any_worker::WorkerEvent& event);
  void requestShutdown();
  bool checkAndLoadBusSetupFromFile(rokubimini::setup::SetupPtr setup, const std::string& setupFile);
  bool createRokubiminisFromSetup(const rokubimini::setup::SetupPtr& setup);
  bool loadBusManagersSetup();
  bool createAndConfigureRokubimini(const std::shared_ptr<rokubimini::setup::Rokubimini> rokubiminiSetup);
  void addBusManager(std::unique_ptr<RokubiminiBusManager> busManager);

  std::shared_ptr<any_worker::Worker> updateWorker_{nullptr};
  std::atomic<bool> isRunning_{false};
  std::atomic<bool> shutdownRequested_{false};
  std::vector<std::shared_ptr<Rokubimini>> rokubiminis_;
  // std::unordered_map<std::unique_ptr<RokubiminiBusManager>, std::vector<std::unique_ptr<Rokubimini>>> mapOfRokubiminisToBusManagers_;
  std::vector<std::unique_ptr<RokubiminiBusManager>> busManagers_;

  rokubimini::setup::SetupPtr createSetup() const;
  void handleSignal(const int signum);

private:
  bool standalone_{true};
  double timeStep_{0.0};
  std::string configurationFile_{""};

};
} // namespace rokubimini

#endif /* MANAGER_HPP */