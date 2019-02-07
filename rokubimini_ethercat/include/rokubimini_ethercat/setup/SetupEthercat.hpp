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
class SetupEthercat : public rokubimini::setup::Setup
{
public:
  /*!
   * Constructor, setting all members to default.
   */
  SetupEthercat();

  /*!
   * Destructor.
   */
  virtual ~SetupEthercat() = default;

  /*!
   * Create a pointer containing a new ANYdrive setup.
   * @return Pointer to a new ANYdrive setup.
   */
  virtual rokubimini::setup::Rokubimini* createRokubimini() const override;
};

} // setup
} // rokubimini_ethercat
}