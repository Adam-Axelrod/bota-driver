#include <rokubimini/Rokubimini.hpp>
#include <rokubimini_bus_manager/BusManager.hpp>

namespace rokubimini
{
typedef enum BusType
{
  SERIAL = 1,
  ETHERCAT = 2
} busType;

std::map<std::string, busType> BUS_TYPE_NUM = { { "serial", SERIAL }, { "ethercat", ETHERCAT } };
using NodeHandlePtr = std::shared_ptr<ros::NodeHandle>;

/**
 * @fn bool createBusManagersFromParamServer(std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers,
                                      const NodeHandlePtr& nh)
 *
 * @brief Creates the Bus Managers from the parameter server.
 *
 * @param busManagers The list with the Bus Managers to be filled.
 * @param nh The ROS NodeHandle to access the parameter server.
 */
bool createBusManagersFromParamServer(std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers,
                                      const NodeHandlePtr& nh);

/**
 * @fn std::unique_ptr<RokubiminiBusManager> createBusManager(const std::string& busName,
                                                       std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers,
                                                       const NodeHandlePtr& nh)
 *
 * @brief Creates a Bus Managers given a name.
 *
 * @param busName The name of the bus.
 * @param busManagers The list with the Bus Managers to be filled.
 * @param nh The ROS NodeHandle to access the parameter server.
 * @return A unique_ptr to a newly created bus manager.
 */
std::unique_ptr<RokubiminiBusManager> createBusManager(const std::string& busName,
                                                       std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers,
                                                       const NodeHandlePtr& nh);

/**
 * @fn busType getBusType(const std::string& busType, const NodeHandlePtr& nh)
 *
 * @brief Returns the type of the bus (enum) from a given string.
 *
 * @param busType The string of the bus type.
 * @param nh The ROS NodeHandle to access the parameter server.
 * @return The bus type enumeration.
 */
busType getBusType(const std::string& busType, const NodeHandlePtr& nh);

/**
 * @fn bool loadBusSetups(std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers, const NodeHandlePtr& nh)
 *
 * @brief Loads all the bus setups from  parameter server.
 *
 * @param busManagers The list with the Bus Managers to be filled.
 * @param nh The ROS NodeHandle to access the parameter server.
 * @return True if the operation was successful.
 */
bool loadBusSetups(std::vector<std::unique_ptr<RokubiminiBusManager>>& busManagers, const NodeHandlePtr& nh);
}  // namespace rokubimini