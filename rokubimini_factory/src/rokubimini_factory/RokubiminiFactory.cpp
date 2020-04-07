

#include <rokubimini/setup/Setup.hpp>

#include <rokubimini_factory/RokubiminiFactory.hpp>
#include <rokubimini_serial/RokubiminiSerial.hpp>
#include <rokubimini_serial/RokubiminiSerialBusManager.hpp>
#include <rokubimini_ethercat/RokubiminiEthercat.hpp>
#include <rokubimini_ethercat/RokubiminiEthercatBusManager.hpp>

using namespace std;
using namespace rokubimini::ethercat;
using namespace rokubimini::serial;
namespace rokubimini
{
    std::shared_ptr<rokubimini::setup::Rokubimini> createRokubiminiSetupFromFile(const yaml_tools::YamlNode &yamlNode, const std::string &setupFile, vector<unique_ptr<RokubiminiBusManager>> &busManagers)
    {
        std::shared_ptr<rokubimini::setup::Rokubimini> rokubiminiSetup;
        busType productCode;
        if (yamlNode.hasKey("product_code"))
        {
            productCode = parseProductCodeFromYamlNode(yamlNode);
            switch (productCode)
            {
            case ETHERCAT:
            {
                auto ethercatSetup = make_shared<rokubimini::ethercat::setup::RokubiminiEthercat>();
                ethercatSetup->fromFile(yamlNode, setupFile);
                // we need to check if a unique_ptr to 
                // RokubiminiEthercatBusManager already exists. Otherwise
                // make_unique will create a new unique_ptr to a
                // RokubiminiEthercatBusManager (by transferring
                // ownership from a previously created unique_ptr). 
                // This probably will lead to memory leaks. I checked 
                // it without the following process (only with make_unique) 
                // with 4 Rokubimis (2 Serial and 2 Ethercat) and there 
                // were 4 BusManagers created (which is wrong).
                bool busManagerFound = false;
                for (auto &busManager : busManagers)
                {
                    // To check if the busManager is a 
                    // RokubiminiEthercatBusManager, we use it's first 
                    // attached RokubiminiSetup's productCode.
                    if (busManager->getRokubiminiSetups()[0]->productCode_ == ETHERCAT)
                    {
                        busManager->addRokubiminiSetupToList(ethercatSetup);
                        busManagerFound = true;
                        break;
                    };
                }
                if (!busManagerFound)
                {
                    auto busManager = make_unique<RokubiminiEthercatBusManager>();
                    busManager->addRokubiminiSetupToList(ethercatSetup);
                    busManagers.push_back(move(busManager));
                }
                rokubiminiSetup = static_pointer_cast<rokubimini::setup::Rokubimini>(ethercatSetup);
                break;
            }
            case SERIAL:
            {
                auto serialSetup = make_shared<rokubimini::serial::setup::RokubiminiSerial>();
                serialSetup->fromFile(yamlNode, setupFile);
                // we need to check if a unique_ptr to 
                // RokubiminiSerialBusManager already exists. Otherwise
                // make_unique will create a new unique_ptr to a
                // RokubiminiSerialBusManager (by transferring
                // ownership from a previously created unique_ptr). 
                // This probably will lead to memory leaks. I checked 
                // it without the following process (only with make_unique) 
                // with 4 Rokubimis (2 Serial and 2 Ethercat) and there 
                // were 4 BusManagers created (which is wrong).
                bool busManagerFound = false;
                for (auto &busManager : busManagers)
                {
                    // To check if the busManager is a 
                    // RokubiminiSerialBusManager, we use it's first 
                    // attached RokubiminiSetup's productCode.
                    if (busManager->getRokubiminiSetups()[0]->productCode_ == SERIAL)
                    {
                        busManager->addRokubiminiSetupToList(serialSetup);
                        busManagerFound = true;
                        break;
                    };
                }
                if (!busManagerFound)
                {
                    auto busManager = make_unique<RokubiminiSerialBusManager>();
                    busManager->addRokubiminiSetupToList(serialSetup);
                    busManagers.push_back(move(busManager));
                }
                rokubiminiSetup = static_pointer_cast<rokubimini::setup::Rokubimini>(serialSetup);
                break;
            }
            default:
                MELO_ERROR("Wrongly typed product code in a rokubimini setup!");
                rokubiminiSetup = nullptr;
                break;
            }
        }
        else
        {
            MELO_ERROR("Could not find product code of one Rokubimini in the Bus Setup file!");
            rokubiminiSetup = nullptr;
        }
        return rokubiminiSetup;
    }

    busType parseProductCodeFromYamlNode(const yaml_tools::YamlNode &yamlNode)
    {
        auto productCode = yamlNode["product_code"].as<std::uint32_t>();
        return (busType)productCode;
    }

    rokubimini::Rokubimini *createRokubiminiFactory(const std::shared_ptr<rokubimini::setup::Rokubimini> rokubiminiSetup)
    {
        rokubimini::Rokubimini *rokubimini = nullptr;
        auto productCode = rokubiminiSetup->productCode_;
        switch (productCode)
        {
        case ETHERCAT:
        {
            rokubimini = new RokubiminiEthercat();
            break;
        }
        case SERIAL:
        {
            rokubimini = new RokubiminiSerial();
            break;
        }
        default:
            MELO_ERROR("Wrongly typed product code in a rokubimini setup!");
            break;
        }
        return (rokubimini::Rokubimini *)rokubimini;
    }
    void loadBusSetupFromFile(rokubimini::setup::SetupPtr setup, const std::string &setupFile, vector<unique_ptr<RokubiminiBusManager>> &busManagers)
    {
        yaml_tools::YamlNode yamlNode = yaml_tools::YamlNode::fromFile(setupFile);
        if (yamlNode.hasKey("rokubiminis"))
        {
            // Clear the rokubiminis first.
            setup->rokubiminis_.clear();

            const yaml_tools::YamlNode rokubiminis = yamlNode["rokubiminis"];

            for (size_t i = 0; i < rokubiminis.size(); i++)
            {
                auto rokubimini = createRokubiminiSetupFromFile(rokubiminis[i], setupFile, busManagers);
                setup->rokubiminis_.push_back(rokubimini);
            }
            MELO_INFO("Number of bus managers: %lu", busManagers.size());
            MELO_INFO("Number of RokubiminiSetups: %lu", setup->rokubiminis_.size());
        }
    }

    bool checkAndLoadBusSetupFromFile(rokubimini::setup::SetupPtr setup, const std::string &setupFile, vector<unique_ptr<RokubiminiBusManager>> &busManagers)
    {
        // If loadSetup() without argument is called, the setupFile is empty.
        // In this case, the default setup is used.
        if (!setupFile.empty())
        {
            MELO_WARN("Trying to open setup file");
            try
            {
                loadBusSetupFromFile(setup, setupFile, busManagers);
                // setup->fromFile(setupFile);
            }
            catch (const message_logger::log::melo_fatal &exception)
            {
                MELO_ERROR_STREAM("Caught an exception while loading the setup: " << exception.what());
                return false;
            }
        }
        return true;
    }
    rokubimini::setup::SetupPtr createSetup()
    {
        return rokubimini::setup::SetupPtr(new rokubimini::setup::Setup());
    }
    rokubimini::setup::SetupPtr loadBusSetup(const std::string &configurationFile, vector<unique_ptr<RokubiminiBusManager>> &busManagers)
    {
        auto setup = createSetup();
        if (!checkAndLoadBusSetupFromFile(setup, configurationFile, busManagers))
        {
            MELO_ERROR("Could not load Bus Setup from file!");
            return nullptr;
        }
        return setup;
    }

} // namespace rokubimini