
#include <rokubimini_serial/RokubiminiSerialBusManager.hpp>

namespace rokubimini
{
  namespace serial
  {

    bool RokubiminiSerialBusManager::loadSetup(std::vector<std::shared_ptr<rokubimini::Rokubimini>> & rokubiminis) 
    {
      // assert(std::dynamic_pointer_cast<setup::SetupSerial>(setup));

      // Loop through all Rokubiminis and create their buses.
      for (unsigned int i = 0; i < attachedRokubiminiSetups_.size(); i++)
      {
        const auto rokubiminiSetup = attachedRokubiminiSetups_[i];
        const auto rokubiminiSerialSetup =
            std::dynamic_pointer_cast<setup::RokubiminiSerial>(rokubiminiSetup);

        const std::string port = rokubiminiSerialSetup->serialPort_;
        if (port.empty())
        {
          MELO_ERROR_STREAM("Rokubimini '" << rokubiminiSetup->name_ << "': The name of the port is empty.");
          return false;
        }
        // const auto rokubimini = rokubiminiManager->getRokubimini(rokubiminiSerialSetup->name_);
        for (const auto &rokubimini : rokubiminis)
        {
          if (rokubimini->getName() == rokubiminiSerialSetup->name_)
          {
            auto rokubimini_ = (RokubiminiSerial *)(rokubimini.get());
            if (!addRokubiminiToBus(rokubimini_, rokubiminiSerialSetup))
            {
              return false;
            }
          }
        }
        // const auto rokubimini = dynamic_cast<RokubiminiSerial *>(rokubiminis[i].get());

        // if (!addRokubiminiToBus(rokubimini, rokubiminiSerialSetup))
        // {
        //   return false;
        // }
      }

      return true;
    }

    bool RokubiminiSerialBusManager::addRokubiminiToBus(
        RokubiminiSerial *rokubimini,
        const std::shared_ptr<setup::RokubiminiSerial> rokubiminiSerialSetup) const
    {

      auto implPtr = std::make_shared<RokubiminiSerialImpl>(
          rokubiminiSerialSetup->name_, rokubiminiSerialSetup->serialPort_, rokubiminiSerialSetup->baudRate_);

      rokubimini->setImplPointer(implPtr);
      return true;
    }

  } // namespace serial
} // namespace rokubimini