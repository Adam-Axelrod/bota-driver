/*!
 * @file	memory_tools.cpp
 * @author	Philipp Leemann
 * @date	Sep, 2017
 */

#include "cosmo/memory_tools.hpp"
#include "cosmo/typedefs.hpp"

#include "message_logger/message_logger.hpp"

#include <boost/interprocess/sync/interprocess_sharable_mutex.hpp>
#include <boost/interprocess/sync/sharable_lock.hpp>
#include <boost/thread/thread_time.hpp>  // for boost::get_system_time

#include <sstream>
#include <string>
#include <vector>

namespace cosmo
{
template <class T>
T* findCheck(boost::interprocess::managed_shared_memory& managedShm, const std::string& name)
{
  auto tmp_pair = managedShm.find<T>(name.c_str());
  if (tmp_pair.second == 0 || tmp_pair.first == 0)
  {
    MELO_FATAL_STREAM("Unable to find variable "
                      << name << " in shared memory. Shared memory seems corrupted, you should clean/remove it!");
  }
  return tmp_pair.first;
}

bool removeMemoryPool(const std::string& poolName)
{
  return boost::interprocess::shared_memory_object::remove(poolName.c_str());
}

bool getMemoryInfo(const std::string& poolName, MemoryInfo* info)
{
  boost::interprocess::managed_shared_memory managed_shm;
  try
  {
    managed_shm = { boost::interprocess::open_only, poolName.c_str() };
  }
  catch (...)
  {
    MELO_ERROR_STREAM("No shared memory pool named '" << poolName << "' found!");
    return false;
  }

  try
  {
    info->poolName_ = poolName;
    info->size_ = managed_shm.get_size();
    info->freeMemory_ = managed_shm.get_free_memory();
    info->allDeallocated_ = managed_shm.all_memory_deallocated();
    info->sane_ = managed_shm.check_sanity();
    info->numObjects_ = managed_shm.get_num_named_objects();
    info->numUniques_ = managed_shm.get_num_unique_objects();

    {
      auto pool_mutex = findCheck<boost::interprocess::interprocess_sharable_mutex>(managed_shm, "__PoolMutex");
      const boost::posix_time::ptime abs_time = boost::get_system_time() + boost::posix_time::microseconds(2000000);
      boost::interprocess::sharable_lock<boost::interprocess::interprocess_sharable_mutex> pool_lock(*(pool_mutex),
                                                                                                     abs_time);

      if (pool_lock.owns())
      {
        const auto num_nodes = findCheck<unsigned int>(managed_shm, "__NumNodes");
        const auto topic_list = findCheck<ShmStringVector>(managed_shm, "__TopicList");

        info->numCommunicators_ = *(num_nodes);
        info->numTopics_ = topic_list->size();

        for (const auto& topic : *(topic_list))
        {
          const NodeInfoAllocator alloc_inst(managed_shm.get_segment_manager());
          auto sm_mutex =
              findCheck<boost::interprocess::interprocess_sharable_mutex>(managed_shm, (topic + "__Mutex").c_str());
          const auto sm_num_publishers = findCheck<unsigned int>(managed_shm, (topic + "__NumSubscribers").c_str());
          const auto sm_num_subscribers = findCheck<unsigned int>(managed_shm, (topic + "__NumPublishers").c_str());
          const auto sm_counter = findCheck<unsigned long int>(managed_shm, (topic + "__Counter").c_str());
          //            const auto smNodeInfos = managedShm.find<Communicator::ShmNodeInfoVector>((topic +
          //            "__NodeInfos").c_str());

          boost::interprocess::sharable_lock<boost::interprocess::interprocess_sharable_mutex> lock(*(sm_mutex));

          TopicInfo topic_info;
          topic_info.topicName_ = topic.c_str();
          topic_info.numSubscribers_ = *(sm_num_subscribers);
          topic_info.numPublishers_ = *(sm_num_publishers);
          topic_info.messageCounter_ = *(sm_counter);
          info->topicInfos_.push_back(std::move(topic_info));
        }
      }
      else
      {
        MELO_ERROR("Unable to lock pool mutex! Shared memory seems corrupted, you should clean/remove it!");
        return false;
      }
    }
  }
  catch (...)
  {
    return false;
  }

  return true;
}

std::string memoryInfoToString(const MemoryInfo& info)
{
  std::ostringstream out_stream;
  out_stream << "Shared memory '" << info.poolName_ << "' details:\n"
             << "  Size: " << info.size_ << "\n"
             << "  Free memory: " << info.freeMemory_ << "\n"
             << "  All deallocated: " << (info.allDeallocated_ ? "True" : "False") << "\n"
             << "  Sanity check result: " << (info.sane_ ? "True" : "False") << "\n"
             << "  Number of named objects: " << info.numObjects_ << "\n"
             << "  Number of unique objects: " << info.numUniques_ << "\n\n"
             << "Memory content:\n"
             << "  Number of communicators: " << info.numCommunicators_ << "\n"
             << "  Number of topics: " << info.numTopics_ << "\n\n";

  for (const auto& topic_info : info.topicInfos_)
  {
    out_stream << "  Topic " << topic_info.topicName_ << "\n"
               << "    Number of Subscribers: " << topic_info.numSubscribers_ << "\n"
               << "    Number of Publishers: " << topic_info.numPublishers_ << "\n"
               << "    Message counter: " << topic_info.messageCounter_ << "\n";
  }
  return out_stream.str();
}
}  // namespace cosmo
