// signal handler
#include <signal_handler/SignalHandler.hpp>

#include <rokubimini_ethercat/RokubiminiManagerEthercat.hpp>

namespace rokubimini {
namespace ethercat {

RokubiminiManagerEthercat::RokubiminiManagerEthercat(
    const bool standalone,
    const bool installSignalHandler,
    const double timeStep) :
standalone_(standalone),
timeStep_(timeStep)
{
  if (installSignalHandler) {
    signal_handler::SignalHandler::bindAll(&RokubiminiManagerEthercat::handleSignal, this);
  }

  setBusManager(std::make_shared<RokubiminiEthercatBusManager>());
}

RokubiminiEthercat* RokubiminiManagerEthercat::getRokubimini(const std::string& name) const {
  for (auto& rokubimini : rokubiminis_) {
    if (rokubimini->getName() == name) {
      return dynamic_cast<RokubiminiEthercat*>(rokubimini.get());
    }
  }

  return new RokubiminiEthercat();
}

std::vector<RokubiminiEthercat*> RokubiminiManagerEthercat::getRokubiminis() const {
  std::vector<RokubiminiEthercat*> rokubiminiOut;
  rokubiminiOut.reserve(rokubiminis_.size());
  for(const auto& rokubimini : rokubiminis_) {
    rokubiminiOut.emplace_back(rokubimini.get()); 
  }
  return rokubiminiOut; 
}

bool RokubiminiManagerEthercat::loadSetup(const std::string& setupFile) {
  auto setup = this->createSetup();
  if(!checkAndLoadSetupFromFile(setup, setupFile)) {
    return false;
  }

  return loadSetup(setup);
}

bool RokubiminiManagerEthercat::loadSetup(const std::string& setupFile, soem_interface::EthercatBusBase* bus) {
  if(bus == nullptr) {
    return false;
  }

  auto setup = this->createSetup();
  if(!checkAndLoadSetupFromFile(setup, setupFile)) {
    return false;
  }

  return loadSetup(setup, bus);
}


bool RokubiminiManagerEthercat::loadSetup(const std::string& setupFile, const std::unordered_map<std::string, soem_interface::EthercatBusBase*>& buses) {
  auto setup = this->createSetup();
  if(!checkAndLoadSetupFromFile(setup, setupFile)) {
    return false;
  }

  return loadSetup(setup, buses);
}

bool RokubiminiManagerEthercat::checkAndLoadSetupFromFile(rokubimini::setup::SetupPtr setup, const std::string& setupFile) {
  // If loadSetup() without argument is called, the setupFile is empty.
  // In this case, the default setup is used.

  if (!setupFile.empty()) {
    try {
      setup->fromFile(setupFile);
    }
    catch (const message_logger::log::melo_fatal& exception) {
      MELO_ERROR_STREAM("Caught an exception while loading the setup: " << exception.what());
      return false;
    }
  }
  return true;  
}


rokubimini::setup::SetupPtr RokubiminiManagerEthercat::createSetup() const {
  // setup ethercat
  return rokubimini::setup::SetupPtr(new setup::SetupEthercat());
}

bool RokubiminiManagerEthercat::addRokubiminiToBus(soem_interface::EthercatBusBase* bus, const std::shared_ptr<rokubimini::setup::Rokubimini> rokubiminiSetup) {
  if(!createAndConfigureRokubimini(rokubiminiSetup)) {
    return false;
  }

  const auto& rokubiminiEthercatSetup =
      std::dynamic_pointer_cast<setup::RokubiminiEthercat>(rokubiminiSetup);

  if(!busManagerPtr_->addRokubiminiToBus(getRokubimini(rokubiminiSetup->name_), bus, rokubiminiEthercatSetup)) {
      return false;
  }
  return true;
}

bool RokubiminiManagerEthercat::loadSetup(
  const rokubimini::setup::SetupPtr& setup, 
  const std::unordered_map<std::string, soem_interface::EthercatBusBase*>& buses) {

  rokubiminis_.clear();
  for (const auto& rokubiminiSetup : setup->rokubiminis_) {

    const auto& rokubiminiEthercatSetup =
        std::dynamic_pointer_cast<setup::RokubiminiEthercat>(rokubiminiSetup);

    const std::string busName = rokubiminiEthercatSetup->ethercatBus_;
    const auto& it = buses.find(busName);
    if (it == buses.end()) {
      MELO_ERROR_STREAM("Bus " << busName << " does not exist. Please use the loadSetup(std::string) method to create new busses");
      return false;
    }

    auto bus = buses.at(busName);

    addRokubiminiToBus(bus, rokubiminiSetup);
  }

  return true;
}

bool RokubiminiManagerEthercat::loadSetup(
  const rokubimini::setup::SetupPtr& setup,
  soem_interface::EthercatBusBase* bus) {

  rokubiminis_.clear();

  for (const auto& rokubiminiSetup : setup->rokubiminis_) {

    const auto& rokubiminiEthercatSetup =
        std::dynamic_pointer_cast<setup::RokubiminiEthercat>(rokubiminiSetup);

    if(!(rokubiminiEthercatSetup->ethercatBus_ == bus->getName())) {
      MELO_ERROR_STREAM("Tried to add rokubimini " << rokubiminiSetup->name_ << " to bus " << 
        bus->getName() << ". However, it is configured to be on bus " << 
        rokubiminiEthercatSetup->ethercatBus_ << 
        ". Please check you configuration")
      return false;
    }

    addRokubiminiToBus(bus, rokubiminiSetup);

  }
  return true;
}

bool RokubiminiManagerEthercat::loadSetup(const rokubimini::setup::SetupPtr& setup) {
  rokubiminis_.clear();

  for (const auto& rokubiminiSetup : setup->rokubiminis_) {
    if(!createAndConfigureRokubimini(rokubiminiSetup)) {
      return false;
    }
  }

  if (!busManagerPtr_->loadSetup(setup, this)) {
    return false;
  }

  return true;
}

bool RokubiminiManagerEthercat::createAndConfigureRokubimini(const std::shared_ptr<rokubimini::setup::Rokubimini> rokubiminiSetup){ 
  auto rokubimini = this->createRokubimini();
  if (!rokubimini->loadSetup(rokubiminiSetup.get())) {
    return false;
  }
  if (!addRokubimini(rokubimini)) {
    return false;
  }
  return true;
}

bool RokubiminiManagerEthercat::addRokubimini(RokubiminiEthercat* rokubimini) {
  const std::string name = rokubimini->getName();
  if (rokubiminiExists(name)) {
    MELO_ERROR_STREAM("Cannot add Rokubimini with name '" << name << "', because it already exists.");
    return false;
  }
  rokubiminis_.push_back(std::unique_ptr<RokubiminiEthercat>(rokubimini));
  return true;
}

bool RokubiminiManagerEthercat::rokubiminiExists(const std::string& name) const {
  for (const auto& rokubimini : rokubiminis_) {
    if (rokubimini->getName() == name) {
      return true;
    }
  }
  return false;
}

bool RokubiminiManagerEthercat::startup() {
  if (isRunning_) {
    MELO_WARN_STREAM("Cannot start up, Rokubimini Manager is already running.");
    return false;
  }

  MELO_INFO_STREAM("Starting up Rokubimini Manager ...");

  if (!busManagerPtr_) {
    throw message_logger::log::melo_fatal("Cannot start up, communication manager has not been set.");
  }

  for (const auto& rokubimini : rokubiminis_) {
    rokubimini->startupWithoutCommunication();
  }

  if (!busManagerPtr_->startupCommunication()) {
    for (const auto& rokubimini : rokubiminis_) {
      rokubimini->shutdownWithoutCommunication();
    }
    return false;
  }

  busManagerPtr_->setBussesPreOperational();
  // Sleep for some time to give the slave time to execute the pre-op cb
  soem_interface::threadSleep(0.5);

  for (const auto& rokubimini : rokubiminis_) {
    rokubimini->startupWithCommunication();
  }

  busManagerPtr_->setBussesSafeOperational();
  busManagerPtr_->setBussesOperational();

  if (standalone_) {
    any_worker::WorkerOptions updateWorkerOptions;
    updateWorkerOptions.callback_ = std::bind(&RokubiminiManagerEthercat::updateWorkerCb, this, std::placeholders::_1);
    updateWorkerOptions.defaultPriority_ = 90;
    updateWorkerOptions.name_ = "RokubiminiManagerEthercat::updateWorker";
    updateWorkerOptions.timeStep_ = timeStep_;
    updateWorkerOptions.enforceRate_ = true;
    updateWorker_.reset(new any_worker::Worker(updateWorkerOptions));
    if (!updateWorker_->start()) {
      throw message_logger::log::melo_fatal("Update worker could not be started.");
    }
  }


  isRunning_ = true; 
  return true;
}

bool RokubiminiManagerEthercat::update() {
  updateCommunicationManagerReadMessages();
  updateProcessReadings();
  updateSendStagedCommands();
  updateCommunicationManagerWriteMessages();
  return true;
}

void RokubiminiManagerEthercat::updateCommunicationManagerReadMessages() {
  busManagerPtr_->readAllBuses();
}

void RokubiminiManagerEthercat::updateProcessReadings() {
  for (const auto& rokubimini : rokubiminis_) {
    rokubimini->updateProcessReading();
  }
}

void RokubiminiManagerEthercat::updateSendStagedCommands() {
  for (const auto& rokubimini : rokubiminis_) {
    rokubimini->updateSendStagedCommand();
  }
}

void RokubiminiManagerEthercat::updateCommunicationManagerWriteMessages() {
  busManagerPtr_->writeToAllBuses();
}

void RokubiminiManagerEthercat::shutdown() {
  if (!isRunning_) {
    MELO_WARN_STREAM("Cannot shut down, Rokubimini Manager is not running.");
    return;
  }

  // If not in standalone mode, the exterior worker is already shutdown at this point.
  // For this reason, a temporary worker has to take over the job.
  if (!standalone_) {
    any_worker::WorkerOptions updateWorkerOptions;
    updateWorkerOptions.callback_ = std::bind(&RokubiminiManagerEthercat::updateWorkerCb, this, std::placeholders::_1);
    updateWorkerOptions.defaultPriority_ = 90;
    updateWorkerOptions.name_ = "RokubiminiManagerEthercat::updateWorker (shutdown)";
    updateWorkerOptions.timeStep_ = timeStep_;
    updateWorkerOptions.enforceRate_ = true;
    updateWorker_.reset(new any_worker::Worker(updateWorkerOptions));
    if (!updateWorker_->start()) {
      MELO_ERROR_STREAM("Update worker (shutdown) could not be started.");
    }
  }
  for (const auto& rokubimini : rokubiminis_) {
    rokubimini->shutdownWithCommunication();
  }
  // Stop the worker here (in both modes, standalone and not).
  updateWorker_->stop(true);
  busManagerPtr_->shutdownAllBuses();
  for (const auto& rokubimini : rokubiminis_) {
    rokubimini->shutdownWithoutCommunication();
  }

  isRunning_ = false;
}

RokubiminiEthercat* RokubiminiManagerEthercat::createRokubimini() const {
  return new RokubiminiEthercat();
}

bool RokubiminiManagerEthercat::updateWorkerCb(const any_worker::WorkerEvent& event) {
  return update();
}

void RokubiminiManagerEthercat::requestShutdown() {
  shutdownRequested_ = true;
  // shutdown processes which take a longer period of time
}

void RokubiminiManagerEthercat::handleSignal(const int signum) {
  MELO_INFO_STREAM("Received signal (" << signum << "), requesting shutdown ...");
  requestShutdown();
  if (signum == SIGSEGV)
  {
    signal(signum, SIG_DFL);
    kill(getpid(), signum);
  }
}

} // namespace ethercat
} // namespace rokubimini