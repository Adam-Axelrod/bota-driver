// signal handler
#include <bota_signal_handler/SignalHandler.hpp>
#include <rokubimini_manager/Manager.hpp>
#include <rokubimini_factory/RokubiminiFactory.hpp>
#include <utility>

namespace rokubimini
{
RokubiminiManager::RokubiminiManager(const bool standalone, const bool installSignalHandler, const double timeStep,
                                     NodeHandlePtr nh)
  : busManagers_(), standalone_(standalone), timeStep_(timeStep), nh_(std::move(nh))
{
  if (installSignalHandler)
  {
    signal_handler::SignalHandler::bindAll(&RokubiminiManager::handleSignal, this);
  }
}
std::shared_ptr<Rokubimini> RokubiminiManager::getRokubimini(const std::string& name) const
{
  for (const auto& bus_manager_ptr : busManagers_)
  {
    if (bus_manager_ptr->hasRokubimini(name))
    {
      return bus_manager_ptr->getRokubimini(name);
    }
  }
  ROS_ERROR_STREAM("Could not find Rokubimini with the name: " << name);
  return nullptr;
}
std::vector<std::shared_ptr<Rokubimini>> RokubiminiManager::getRokubiminis() const
{
  std::vector<std::shared_ptr<Rokubimini>> rokubimini_out;
  for (const auto& bus_manager_ptr : busManagers_)
  {
    auto rokubiminis = bus_manager_ptr->getRokubiminis();
    rokubimini_out.insert(std::end(rokubimini_out), std::begin(rokubiminis), std::end(rokubiminis));
  }
  return rokubimini_out;
}
bool RokubiminiManager::loadSetup()
{
  if (!rokubimini::loadBusSetups(busManagers_, nh_))
  {
    ROS_ERROR("Could not load Bus Setup");
    return false;
  }
  return true;
}

void RokubiminiManager::setNodeHandle(const std::shared_ptr<ros::NodeHandle>& nh) const
{
  for (const auto& bus_manager : busManagers_)
  {
    bus_manager->setNodeHandle(nh);
  }
}
void RokubiminiManager::createRokubiminiRosPublishers() const
{
  for (const auto& bus_manager : busManagers_)
  {
    bus_manager->createRokubiminiRosPublishers();
  }
}
void RokubiminiManager::createRokubiminiRosServices() const
{
  for (const auto& bus_manager : busManagers_)
  {
    bus_manager->createRokubiminiRosServices();
  }
}
void RokubiminiManager::publishRosMessages() const
{
  for (const auto& bus_manager : busManagers_)
  {
    bus_manager->publishRosMessages();
  }
}

bool RokubiminiManager::startup()
{
  if (isRunning_)
  {
    ROS_WARN_STREAM("Cannot start up, Rokubimini Manager is already running.");
    return false;
  }
  ROS_DEBUG_STREAM("Starting up Rokubimini Manager ...");
  if (busManagers_.empty())
  {
    throw ros::Exception("Cannot start up, a communication manager has not been set.");
  }
  for (const auto& bus_manager : busManagers_)
  {
    bus_manager->startupWithoutCommunication();
  }
  for (const auto& bus_manager_ptr : busManagers_)
  {
    if (!bus_manager_ptr->startupCommunication())
    {
      bus_manager_ptr->shutdownWithoutCommunication();
      return false;
    }
  }
  for (const auto& bus_manager_ptr : busManagers_)
  {
    bus_manager_ptr->setConfigMode();
  }
  for (const auto& bus_manager_ptr : busManagers_)
  {
    bus_manager_ptr->startupWithCommunication();
  }
  for (const auto& bus_manager_ptr : busManagers_)
  {
    bus_manager_ptr->setRunMode();
  }
  if (standalone_)
  {
    bota_worker::WorkerOptions update_worker_options;
    update_worker_options.callback_ = std::bind(&RokubiminiManager::updateWorkerCb, this, std::placeholders::_1);
    update_worker_options.defaultPriority_ = 90;
    update_worker_options.name_ = "RokubiminiManager::updateWorker";
    update_worker_options.timeStep_ = timeStep_;
    update_worker_options.enforceRate_ = true;
    updateWorker_.reset(new bota_worker::Worker(update_worker_options));
    if (!updateWorker_->start())
    {
      throw ros::Exception("Update worker could not be started.");
    }
  }
  isRunning_ = true;
  return true;
}
bool RokubiminiManager::update()
{
  updateCommunicationManagerReadMessages();
  updateProcessReadings();
  updateCommunicationManagerWriteMessages();
  return true;
}
void RokubiminiManager::updateCommunicationManagerReadMessages()
{
  for (const auto& bus_manager_ptr : busManagers_)
  {
    bus_manager_ptr->readBus();
  }
}
void RokubiminiManager::updateProcessReadings()
{
  for (const auto& bus_manager_ptr : busManagers_)
  {
    bus_manager_ptr->updateProcessReading();
  }
}

void RokubiminiManager::updateCommunicationManagerWriteMessages()
{
  for (const auto& bus_manager_ptr : busManagers_)
  {
    bus_manager_ptr->writeToBus();
  }
}
void RokubiminiManager::shutdown()
{
  if (!isRunning_)
  {
    ROS_WARN_STREAM("Cannot shut down, Rokubimini Manager is not running.");
    return;
  }
  // If not in standalone mode, the exterior worker is already shutdown at this point.
  // For this reason, a temporary worker has to take over the job.
  if (!standalone_)
  {
    bota_worker::WorkerOptions update_worker_options;
    update_worker_options.callback_ = std::bind(&RokubiminiManager::updateWorkerCb, this, std::placeholders::_1);
    update_worker_options.defaultPriority_ = 90;
    update_worker_options.name_ = "RokubiminiManager::updateWorker (shutdown)";
    update_worker_options.timeStep_ = timeStep_;
    update_worker_options.enforceRate_ = true;
    updateWorker_.reset(new bota_worker::Worker(update_worker_options));
    if (!updateWorker_->start())
    {
      ROS_ERROR_STREAM("Update worker (shutdown) could not be started.");
    }
  }
  for (const auto& bus_manager_ptr : busManagers_)
  {
    bus_manager_ptr->shutdownWithCommunication();
  }
  // Stop the worker here (in both modes, standalone and not).
  updateWorker_->stop(true);
  for (const auto& bus_manager_ptr : busManagers_)
  {
    bus_manager_ptr->shutdownBus();
  }
  for (const auto& bus_manager_ptr : busManagers_)
  {
    bus_manager_ptr->shutdownWithoutCommunication();
  }
  isRunning_ = false;
}

bool RokubiminiManager::updateWorkerCb(const bota_worker::WorkerEvent& event)
{
  return update();
}
void RokubiminiManager::requestShutdown()
{
  shutdownRequested_ = true;
  // shutdown processes which take a longer period of time
}
void RokubiminiManager::handleSignal(const int signum)
{
  ROS_INFO_STREAM("Received signal (" << signum << "), requesting shutdown ...");
  requestShutdown();
  if (signum == SIGSEGV)
  {
    signal(signum, SIG_DFL);
    kill(getpid(), signum);
  }
}
}  // namespace rokubimini