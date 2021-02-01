#include <rokubimini/Rokubimini.hpp>
#include <rokubimini_bus_manager/BusManager.hpp>

namespace rokubimini
{
typedef enum BusType
{
  SERIAL = 1,
  ETHERCAT = 2
} busType;
using NodeHandlePtr = std::shared_ptr<ros::NodeHandle>;
/**
 * @fn rokubimini::setup::SetupPtr loadBusSetup(std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers,
                                         NodeHandlePtr nh)
 *
 * @brief Creates a \a Setup from the parameter server.
 *
 * This function creates a \a Setup, loads into it the bus
 * setups from the parameter server, creates the relevant list with the
 * busManagers and returns a pointer to the \a Setup created.
 *
 * @param busManagers The list of \a busManagers which will be filled
 * based on the parameters from the parameter server
 * @param nh The ROS NodeHandle to access the parameter server.
 *
 */
rokubimini::setup::SetupPtr loadBusSetup(std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers,
                                         const NodeHandlePtr& nh);

/**
 * @fn busType parseProductCode(const std::string& productCode, NodeHandlePtr nh)
 *
 * @brief Parses the Product Code from the parameter server.
 *
 * @param productCode The path in parameter server to search the product code.
 * @param nh The ROS NodeHandle to access the parameter server.
 * @return The type of device parsed from product code.
 */

busType parseProductCode(const std::string& productCode, const NodeHandlePtr& nh);

/**
 * @fn std::shared_ptr<rokubimini::Rokubimini>
createRokubiminiFactory(const std::shared_ptr<rokubimini::setup::Rokubimini>& rokubiminiSetup, NodeHandlePtr nh)
 *
 * @brief Creates an implementation-specific Rokubimini instance
 *
 * This function creates a Rokubimini instance based on the
 * rokubiminiSetup. The product code is checked and based on this
 * the relevant Rokubimini instance is created.
 *
 * @param rokubiminiSetup The implementation-specific Rokubimini Setup.
 * @param nh The ROS NodeHandle to access the parameter server.
 * @return The Rokubimini instance.
 *
 */

std::shared_ptr<rokubimini::Rokubimini>
createRokubiminiFactory(const std::shared_ptr<rokubimini::setup::Rokubimini>& rokubiminiSetup, const NodeHandlePtr& nh);

/**
 * @fn rokubimini::setup::SetupPtr createSetup()
 *
 * @brief Creates an empty generic Setup. This
 * will have in a list all the Rokubimini Setups.
 *
 */

rokubimini::setup::SetupPtr createSetup();

/**
 * @fn bool loadBusSetupFromParamServer(const rokubimini::setup::SetupPtr& setup,
                                 std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers, NodeHandlePtr nh)
 *
 * @brief Loads and creates all the Rokubimini Setups along with the corresponding Bus Managers from the Parameter
 Server.
 * Calls \a createRokubiminiSetup().
 *
 *
 * @param setup The Setup to be filled with all the Rokubimini Setups.
 * @param busManagers The list with the Bus Managers to be filled.
 * @param nh The ROS NodeHandle to access the parameter server.
 * @return The bus setup loaded.
 *
 */

bool loadBusSetupFromParamServer(const rokubimini::setup::SetupPtr& setup,
                                 std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers,
                                 const NodeHandlePtr& nh);

/**
 * @fn std::shared_ptr<rokubimini::setup::Rokubimini>
createRokubiminiSetup(const std::string& rokubiminiName,
                      std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers, NodeHandlePtr nh)
 *
 * @brief Creates a Rokubimini Setup and Bus Managers.
 *
 * This function actually creates the implementation-specific
 * Rokubimini Setup based on the Product Code given in the parameter server
 * for each Rokubimini. Then it creates a Bus Manager (if it doesn't
 * exist) and adds the newly created Rokubimini Setup to the list of
 * the Bus Manager. Finally it adds the Bus Manager to the list which
 * the Manager keeps.
 *
 * @param rokubiminiName The path with the name of the specific rokubimini.
 * @param busManagers The list with the Bus Managers to be filled.
 * @param nh The ROS NodeHandle to access the parameter server.
 *
 * @todo Find a better way to implement this:
 * We need to check if a unique_ptr to
 * RokubiminiEthercatBusManager and RokubiminiSerialBusManager already
 * exists. Otherwise
 * make_unique will create a new unique_ptr to a
 * RokubiminiEthercatBusManager and RokubiminiSerialBusManager (by transferring
 * ownership from a previously created unique_ptr).
 * This probably will lead to memory leaks. I checked
 * it without the following process (only with
 * make_unique) with 4 Rokubimis (2 Serial and 2
 * Ethercat) and there were 4 BusManagers created (which
 * is wrong).
 */

std::shared_ptr<rokubimini::setup::Rokubimini>
createRokubiminiSetup(const std::string& rokubiminiName,
                      std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers, const NodeHandlePtr& nh);
}  // namespace rokubimini