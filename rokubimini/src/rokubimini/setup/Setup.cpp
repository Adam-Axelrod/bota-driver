// rokubimini
#include "rokubimini/setup/Setup.hpp"

namespace rokubimini
{
namespace setup
{
Setup::Setup()
{
  // Create the default setup.
  rokubiminis_.push_back(this->createRokubimini());
}

void Setup::fromFile(const std::string& setupFile)
{
  // Load the setup from the file.
  yaml_tools::YamlNode yamlNode = yaml_tools::YamlNode::fromFile(setupFile);

  if (yamlNode.hasKey("rokubiminis"))
  {
    // Clear the rokubiminis first.
    rokubiminis_.clear();

    const yaml_tools::YamlNode rokubiminis = yamlNode["rokubiminis"];
    for (size_t i = 0; i < rokubiminis.size(); i++)
    {
      auto rokubimini = this->createRokubimini();
      rokubimini->fromFile(rokubiminis[i], setupFile);
      rokubiminis_.push_back(rokubimini);
    }
  }
}

std::shared_ptr<Rokubimini> Setup::createRokubimini() const
{
  return std::make_shared<Rokubimini>();
}

}  // namespace setup
}  // namespace rokubimini
