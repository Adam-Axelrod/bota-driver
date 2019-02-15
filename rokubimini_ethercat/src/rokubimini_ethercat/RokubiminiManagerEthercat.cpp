#include <rokubimini_ethercat/RokubiminiManagerEthercat.hpp>


namespace rokubimini {
namespace ethercat {

RokubiminiEthercat* RokubiminiManagerEthercat::getRokubimini(const std::string& name) const {
  for (auto& rokubimini : rokubiminis_) {
    if (rokubimini->getName() == name) {
      return rokubimini.get();
    }
  }

  return new RokubiminiEthercat();
}

bool RokubiminiManagerEthercat::loadSetup(const std::string& setupFile) {
  // If loadSetup() without argument is called, the setupFile is empty.
  // In this case, the default setup is used.
  rokubimini::setup::SetupPtr setup = this->createSetup();
  if (!setupFile.empty()) {
    try {
      setup->fromFile(setupFile);
    }
    catch (const message_logger::log::melo_fatal& exception) {
      MELO_ERROR_STREAM("Caught an exception while loading the setup: " << exception.what());
      return false;
    }
  }
  return loadSetup(setup);
}

setup::SetupPtr RokubiminiManagerEthercat::createSetup() const {
  // setup ethercat
  return rokubimini::setup::SetupPtr(new setup::SetupEthercat());
}

bool RokubiminiManagerEthercat::loadSetup(const setup::SetupPtr& setup) {
  rokubiminis_.clear();

  for (const auto& rokubiminiSetup : setup->rokubiminis_) {
    RokubiminiPtr rokubimini = this->createRokubimini();
    if (!rokubimini->loadSetup(rokubiminiSetup)) {
      return false;
    }
    if (!addRokubimini(rokubimini)) {
      return false;
    }
  }

  if (!busManagerPtr_->loadSetup(setup, this)) {
    return false;
  }

  return true;
}

bool RokubiminiManagerEthercat::addRokubimini(const RokubiminiPtr& rokubimini) {
  const std::string name = rokubimini->getName();
  if (rokubiminiExists(name)) {
    ANYDRIVE_ERROR("Cannot add ANYdrive with name '" << name << "', because it already exists.");
    return false;
  }
  rokubiminis_.push_back(rokubimini);
  return true;
}

bool RokubiminiManagerEthercat::rokubiminiExists(const std::string& name) const
{
  for (const auto& rokubimini : rokubiminis_) {
    if (rokubimini->getName() == name) {
      return true;
    }
  }
  return false;
}

bool RokubiminiManagerEthercat::startup() {
  std::lock_guard<std::recursive_mutex> lock(isRunningMutex_);
  if (isRunning_) {
    MELO_WARN_STREAM("Cannot start up, ANYdrive Manager is already running.");
    return false;
  }

  MELO_INFO_STREAM("Starting up ANYdrive Manager ...");

  if (!busManagerPtr_) {
    throw Exception("Cannot start up, communication manager has not been set.");
  }

  for (const auto& rokubimini : rokubiminis_) {
    rokubimini->startupWithoutCommunication();
  }

  if (!busManagerPtr_->startup()) {
    MELO_WARN_STREAM("[RokubiminiManagerEthercat::startup] ffailed");
    for (const auto& rokubimini : rokubiminis_) {
      rokubimini->shutdownWithoutCommunication();
    }
    return false;
  }

 if (standalone_) {
    any_worker::WorkerOptions updateWorkerOptions;
    updateWorkerOptions.callback_ = std::bind(&RokubiminiManagerEthercat::updateWorkerCb, this, std::placeholders::_1);
    updateWorkerOptions.defaultPriority_ = 90;
    updateWorkerOptions.name_ = "RokubiminiManagerEthercat::updateWorker";
    updateWorkerOptions.timeStep_ = timeStep_;
    updateWorkerOptions.enforceRate_ = true;
    updateWorker_.reset(new any_worker::Worker(updateWorkerOptions));
    if (!updateWorker_->start()) {
      throw Exception("Update worker could not be started.");
    }
  }
  
  for (const auto& rokubimini : rokubiminis_) {
    rokubimini->startupWithCommunication();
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
  busManagerPtr_->updateRead();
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
  busManagerPtr_->updateWrite();
}

void RokubiminiManagerEthercat::shutdown() {
  std::lock_guard<std::recursive_mutex> lock(isRunningMutex_);
  if (!isRunning_) {
    MELO_WARN_STREAM("Cannot shut down, Rokubimini Manager is not running.");
    return;
  }

  MELO_INFO_STREAM("Shutting down Rokubimini Manager ...");
  if (runningCalibration_) {
    runningCalibration_->shutdown();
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
  busManagerPtr_->shutdown();
  for (const auto& rokubimini : rokubiminis_) {
    rokubimini->shutdownWithoutCommunication();
  }

  isRunning_ = false;
}

RokubiminiPtr RokubiminiManagerEthercat::createRokubimini() const {
  return RokubiminiPtr(new Rokubimini());
}

} // namespace ethercat
} // namespace rokubimini