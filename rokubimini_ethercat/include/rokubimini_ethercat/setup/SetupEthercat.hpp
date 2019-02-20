#pragma once

// rokubimini
#include <rokubimini/setup/Setup.hpp>

// rokubimini ethercat
#include "rokubimini_ethercat/setup/RokubiminiEthercat.hpp"

namespace rokubimini {
namespace ethercat {
namespace setup {

/*!
 * Class containing an EtherCAT setup.
 * Contains equivalent data to the setup file.
 * Can be filled manually or by loading the data from a setup file.
 */
class SetupEthercat : public rokubimini::setup::Setup {
 public:
  /*!
   * Constructor, setting all members to default.
   */
  SetupEthercat();

  /*!
   * Destructor.
   */
  ~SetupEthercat() override = default;

  /*!
   * Create a pointer containing a new Rokubimini setup.
   * @return Pointer to a new Rokubimini setup.
   */
  std::shared_ptr<rokubimini::setup::Rokubimini> createRokubimini() const override;
};

}  // namespace setup
}  // namespace ethercat
}  // namespace rokubimini