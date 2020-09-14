/*
 * memory_cleaner.cpp
 *
 *  Created on: Sep, 2017
 *      Author: Philipp Leemann
 */

#include "cosmo/CommunicatorOptions.hpp"
#include "cosmo/memory_tools.hpp"

#include "message_logger/message_logger.hpp"

#include <cstring>
#include <iostream>

void printUsage()
{
  std::cout << "Arguments: " << std::endl
            << "  poolName:  Name of the memory pool to inspect. Default is " << cosmo::defaultMemoryPoolName
            << std::endl;
}

int main(int argc, char** argv)
{
  /// Parse arguments
  std::string memory_pool_name;
  if (argc > 2)
  {
    printUsage();
    return -1;
  }
  else if (argc == 2)
  {
    if (std::strcmp(argv[1], "--help") == 0)
    {  // NOLINT
      printUsage();
      return 0;
    }

    memory_pool_name = argv[1];  // NOLINT
  }
  else
  {
    memory_pool_name = cosmo::defaultMemoryPoolName;
  }

  cosmo::MemoryInfo info;
  if (!cosmo::getMemoryInfo(memory_pool_name, &info))
  {
    MELO_ERROR("Failed to get full memory info, printout below may be inaccurate!");
  }

  std::cout << cosmo::memoryInfoToString(info);

  return 0;
}