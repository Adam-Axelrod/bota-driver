#include <rokubimini/Rokubimini.hpp>
#include <rokubimini_bus_manager/BusManager.hpp>

namespace rokubimini
{

typedef enum busType {
    SERIAL = 1,
    ETHERCAT = 2
} busType;

rokubimini::setup::SetupPtr loadBusSetup(const std::string &configurationFile, std::vector<std::unique_ptr<RokubiminiBusManager>> &busManagers);

busType parseProductCodeFromYamlNode(const yaml_tools::YamlNode &yamlNode);

rokubimini::Rokubimini *createRokubiminiFactory(const std::shared_ptr<rokubimini::setup::Rokubimini> rokubiminiSetup);

} // namespace rokubimini