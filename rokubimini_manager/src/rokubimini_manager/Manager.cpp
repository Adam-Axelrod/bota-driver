// signal handler
#include <signal_handler/SignalHandler.hpp>
#include <rokubimini_manager/Manager.hpp>
#include <rokubimini_factory/RokubiminiFactory.hpp>
namespace rokubimini
{
    RokubiminiManager::RokubiminiManager(
        const bool standalone,
        const bool installSignalHandler,
        const double timeStep) : rokubiminis_(),
                                 busManagers_(),
                                 standalone_(standalone),
                                 timeStep_(timeStep)
    {
        if (installSignalHandler)
        {
            signal_handler::SignalHandler::bindAll(&RokubiminiManager::handleSignal, this);
        }
    }
    Rokubimini *RokubiminiManager::getRokubimini(const std::string &name) const
    {
        for (auto &rokubimini : rokubiminis_)
        {
            if (rokubimini->getName() == name)
            {
                return static_cast<Rokubimini *>(rokubimini.get());
            }
        }
        MELO_ERROR_STREAM("Could not find Rokubimini with the name: " << name);
        return nullptr;
    }
    std::vector<Rokubimini *> RokubiminiManager::getRokubiminis() const
    {
        std::vector<Rokubimini *> rokubiminiOut;
        rokubiminiOut.reserve(rokubiminis_.size());
        for (const auto &rokubimini : rokubiminis_)
        {
            rokubiminiOut.emplace_back(rokubimini.get());
        }
        return rokubiminiOut;
    }
    bool RokubiminiManager::loadSetup(const std::string &configurationFile)
    {
        auto setup = rokubimini::loadBusSetup(configurationFile, busManagers_);
        if (setup == nullptr)
        {
            MELO_ERROR_STREAM("Could not load Bus Setup from file: " << configurationFile);
            return false;
        }
        return createRokubiminisFromSetup(setup);
    }
    bool RokubiminiManager::createRokubiminisFromSetup(const rokubimini::setup::SetupPtr &setup)
    {
        rokubiminis_.clear();
        for (const auto &rokubiminiSetup : setup->rokubiminis_)
        {
            if (!createAndConfigureRokubimini(rokubiminiSetup))
            {
                return false;
            }
        }
        return loadBusManagersSetup();
    }

    bool RokubiminiManager::loadBusManagersSetup()
    {
        for (const auto &busManagerPtr : busManagers_)
        {
            if (!busManagerPtr->loadSetup(rokubiminis_))
                return false;
        }
        return true;
    }
    bool RokubiminiManager::RokubiminiManager::createAndConfigureRokubimini(const std::shared_ptr<rokubimini::setup::Rokubimini> rokubiminiSetup)
    {
        auto rokubimini = rokubimini::createRokubiminiFactory(rokubiminiSetup);
        if (!rokubimini->loadRokubiminiSetup(rokubiminiSetup.get()))
        {
            return false;
        }
        if (!addRokubimini(rokubimini))
        {
            return false;
        }
        return true;
    }

    bool RokubiminiManager::addRokubimini(Rokubimini *rokubimini)
    {
        const std::string name = rokubimini->getName();
        if (rokubiminiExists(name))
        {
            MELO_ERROR_STREAM("Cannot add Rokubimini with name '" << name << "', because it already exists.");
            return false;
        }
        rokubiminis_.push_back(std::shared_ptr<Rokubimini>(rokubimini));
        return true;
    }
    bool RokubiminiManager::rokubiminiExists(const std::string &name) const
    {
        for (const auto &rokubimini : rokubiminis_)
        {
            if (rokubimini->getName() == name)
            {
                return true;
            }
        }
        return false;
    }
    bool RokubiminiManager::startup()
    {
        if (isRunning_)
        {
            MELO_WARN_STREAM("Cannot start up, Rokubimini Manager is already running.");
            return false;
        }
        MELO_INFO_STREAM("Starting up Rokubimini Manager ...");
        if (busManagers_.empty())
        {
            throw message_logger::log::melo_fatal("Cannot start up, a communication manager has not been set.");
        }
        for (const auto &rokubimini : rokubiminis_)
        {
            rokubimini->startupWithoutCommunication();
        }
        for (const auto &busManagerPtr : busManagers_)
        {
            if (!busManagerPtr->startupCommunication())
            {
                // auto rokubiminis = mapOfRokubiminisToBusManagers_.find(move(busManagerPtr))->second;
                // search for the rokubiminis of the failed busManager
                for (const auto &rokubiminiSetup : busManagerPtr->getRokubiminiSetups())
                {
                    auto rokubimini = getRokubimini(rokubiminiSetup->name_);
                    rokubimini->shutdownWithoutCommunication();
                }
                return false;
            }
        }
        for (const auto &busManagerPtr : busManagers_)
        {
            busManagerPtr->doPreStartupActions();
        }
        for (const auto &rokubimini : rokubiminis_)
        {
            rokubimini->startupWithCommunication();
        }
        for (const auto &busManagerPtr : busManagers_)
        {
            busManagerPtr->doPostStartupActions();
        }
        if (standalone_)
        {
            any_worker::WorkerOptions updateWorkerOptions;
            updateWorkerOptions.callback_ = std::bind(&RokubiminiManager::updateWorkerCb, this, std::placeholders::_1);
            updateWorkerOptions.defaultPriority_ = 90;
            updateWorkerOptions.name_ = "RokubiminiManager::updateWorker";
            updateWorkerOptions.timeStep_ = timeStep_;
            updateWorkerOptions.enforceRate_ = true;
            updateWorker_.reset(new any_worker::Worker(updateWorkerOptions));
            if (!updateWorker_->start())
            {
                throw message_logger::log::melo_fatal("Update worker could not be started.");
            }
        }
        isRunning_ = true;
        return true;
    }
    bool RokubiminiManager::update()
    {
        updateCommunicationManagerReadMessages();
        updateProcessReadings();
        updateSendStagedCommands();
        updateCommunicationManagerWriteMessages();
        return true;
    }
    void RokubiminiManager::updateCommunicationManagerReadMessages()
    {
        for (const auto &busManagerPtr : busManagers_)
        {
            busManagerPtr->readAllBuses();
        }
    }
    void RokubiminiManager::updateProcessReadings()
    {
        for (const auto &rokubimini : rokubiminis_)
        {
            rokubimini->updateProcessReading();
        }
    }
    void RokubiminiManager::updateSendStagedCommands()
    {
        for (const auto &rokubimini : rokubiminis_)
        {
            rokubimini->updateSendStagedCommand();
        }
    }
    void RokubiminiManager::updateCommunicationManagerWriteMessages()
    {
        for (const auto &busManagerPtr : busManagers_)
        {
            busManagerPtr->writeToAllBuses();
        }
    }
    void RokubiminiManager::shutdown()
    {
        if (!isRunning_)
        {
            MELO_WARN_STREAM("Cannot shut down, Rokubimini Manager is not running.");
            return;
        }
        // If not in standalone mode, the exterior worker is already shutdown at this point.
        // For this reason, a temporary worker has to take over the job.
        if (!standalone_)
        {
            any_worker::WorkerOptions updateWorkerOptions;
            updateWorkerOptions.callback_ = std::bind(&RokubiminiManager::updateWorkerCb, this, std::placeholders::_1);
            updateWorkerOptions.defaultPriority_ = 90;
            updateWorkerOptions.name_ = "RokubiminiManager::updateWorker (shutdown)";
            updateWorkerOptions.timeStep_ = timeStep_;
            updateWorkerOptions.enforceRate_ = true;
            updateWorker_.reset(new any_worker::Worker(updateWorkerOptions));
            if (!updateWorker_->start())
            {
                MELO_ERROR_STREAM("Update worker (shutdown) could not be started.");
            }
        }
        for (const auto &rokubimini : rokubiminis_)
        {
            rokubimini->shutdownWithCommunication();
        }
        // Stop the worker here (in both modes, standalone and not).
        updateWorker_->stop(true);
        for (const auto &busManagerPtr : busManagers_)
        {
            busManagerPtr->shutdownAllBuses();
        }
        for (const auto &rokubimini : rokubiminis_)
        {
            rokubimini->shutdownWithoutCommunication();
        }
        isRunning_ = false;
    }

    bool RokubiminiManager::updateWorkerCb(const any_worker::WorkerEvent &event)
    {
        return update();
    }
    void RokubiminiManager::RokubiminiManager::requestShutdown()
    {
        shutdownRequested_ = true;
        // shutdown processes which take a longer period of time
    }
    void RokubiminiManager::handleSignal(const int signum)
    {
        MELO_INFO_STREAM("Received signal (" << signum << "), requesting shutdown ...");
        requestShutdown();
        if (signum == SIGSEGV)
        {
            signal(signum, SIG_DFL);
            kill(getpid(), signum);
        }
    }
} // namespace rokubimini