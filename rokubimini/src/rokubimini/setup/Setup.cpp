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

std::shared_ptr<Rokubimini> Setup::createRokubimini() const
{
  return std::make_shared<Rokubimini>();
}

}  // namespace setup
}  // namespace rokubimini
