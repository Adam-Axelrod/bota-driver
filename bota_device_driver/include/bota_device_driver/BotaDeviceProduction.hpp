#pragma once

#include <memory>

#include <any_node/any_node.hpp>

#include <rokubimini_manager/Manager.hpp>

namespace bota_device_driver
{
using namespace rokubimini;

class BotaDeviceProduction : public any_node::Node
{
public:

  BotaDeviceProduction() = delete;
  explicit BotaDeviceProduction(const NodeHandlePtr& nh);
  ~BotaDeviceProduction() override = default;

  bool init() override;
  void cleanup() override;

private:
  std::unique_ptr<RokubiminiManager> rokubiminiManager_;

  NodeHandlePtr nh_;
};

}  // namespace bota_device_driver