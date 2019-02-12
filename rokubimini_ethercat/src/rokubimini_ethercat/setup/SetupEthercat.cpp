// rokubimini ethercat
#include "rokubimini_ethercat/setup/SetupEthercat.hpp"

namespace rokubimini {
namespace ethercat {
namespace setup {

SetupEthercat::SetupEthercat() {
  // Create the default setup again.
  // The reason for this is that Setup() is called before SetupEthercat(),
  // but cannot resolve the virtual method createRokubimini() yet.
  rokubiminis_.clear();
  rokubiminis_.push_back(this->createRokubimini());
}

rokubimini::setup::Rokubimini* SetupEthercat::createRokubimini() const { return new RokubiminiEthercat(); }

}  // namespace setup
}  // namespace ethercat
}  // namespace rokubimini