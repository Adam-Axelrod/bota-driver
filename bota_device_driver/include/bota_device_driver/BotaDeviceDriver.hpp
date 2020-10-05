#pragma once

#include <memory>

#include <any_node/any_node.hpp>

#include <rokubimini_manager/Manager.hpp>

namespace bota_device_driver
{
using namespace rokubimini;

class BotaDeviceDriver : public any_node::Node
{
public:
  using NodeHandlePtr = std::shared_ptr<ros::NodeHandle>;

  BotaDeviceDriver() = delete;
  explicit BotaDeviceDriver(const NodeHandlePtr& nh);
  ~BotaDeviceDriver() override = default;

  bool init() override;
  void cleanup() override;
  bool update(const any_worker::WorkerEvent& event);

private:

  std::unique_ptr<RokubiminiManager> rokubiminiManager_;
  NodeHandlePtr nh_;
};

}  // namespace bota_device_driver