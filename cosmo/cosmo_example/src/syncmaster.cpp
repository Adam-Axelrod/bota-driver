/*
 * syncmaster.cpp
 *
 *  Created on: Jul 2, 2017
 *      Author: gehrinch
 */

#ifndef COSMO_DEBUG_LEVEL1
#define COSMO_DEBUG_LEVEL1
#define COSMO_DEBUG_LEVEL2
#endif

#include "cosmo/SyncMaster.hpp"
#include "cosmo/cosmo.hpp"

#include "message_logger/message_logger.hpp"

#include <sys/time.h>
#include <csignal>

bool G_RUNNING = true;

void signalCallback(int /*unused*/)
{
  G_RUNNING = false;
}

int main()
{
  signal(SIGINT, signalCallback);
  cosmo::SyncMaster sync("test_sync", 1.0);
  sync.start();

  while (G_RUNNING)
  {
    auto msg = sync.waitForSync();
    MELO_INFO_STREAM("Sync: " << msg);
    std::this_thread::sleep_for(std::chrono::milliseconds{ 500 });
  }

  return 0;
}
