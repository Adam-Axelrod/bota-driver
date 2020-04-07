#pragma once

// std
#include <memory>
#include <mutex>

#include <rokubimini/setup/Setup.hpp>
#include <rokubimini/setup/Rokubimini.hpp>
// #include <rokubimini/Manager.hpp>
#include <rokubimini/Rokubimini.hpp>

namespace rokubimini
{

    class RokubiminiManager;

    class RokubiminiBusManager
    {
    public:
        RokubiminiBusManager()
        {
            attachedRokubiminiSetups_.clear();
        };
        ~RokubiminiBusManager() = default;

        virtual bool loadSetup(std::vector<std::shared_ptr<rokubimini::Rokubimini>> & rokubiminis) = 0;
        virtual bool addRokubiminiToBus(
            Rokubimini *rokubimini,
            const std::shared_ptr<setup::Rokubimini> rokubiminiSetup) const;
        virtual void addRokubiminiSetupToList(std::shared_ptr<setup::Rokubimini> rokubiminiSetup);
        virtual bool startupCommunication() { return true; };
        virtual void shutdownAllBuses(){};
        virtual void writeToAllBuses(){};
        virtual void readAllBuses(){};
        virtual void doPreStartupActions(){};
        virtual void doPostStartupActions(){};
        std::vector<std::shared_ptr<setup::Rokubimini>> getRokubiminiSetups(){return attachedRokubiminiSetups_;};

    protected:
        std::vector<std::shared_ptr<setup::Rokubimini>> attachedRokubiminiSetups_;
    };

    // using RokubiminiBusManagerPtr = std::shared_ptr<RokubiminiBusManager>;

} // namespace rokubimini