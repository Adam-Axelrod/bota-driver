/**
 * @authors     Gabriel Hottiger
 * @affiliation ANYbotics
 * @brief       Transform listener abstraction.
 */

#include "geometry_utils/TransformListener.hpp"
#include <message_logger/message_logger.hpp>

namespace geometry_utils
{
bool TransformListener::getPoseStamped(PoseStamped* poseStamped, const std::string& poseFrame,
                                       const std::string& referenceFrame, const Time& time, double timeout) const
{
  // Get transformation
  TransformStamped transform_stamped;
  if (!getTransformation(&transform_stamped, referenceFrame, poseFrame, time, timeout))
  {
    MELO_WARN("[TransformListener] Could not get transformation to pose '%s'.", poseFrame.c_str());
    return false;
  }

  // Get pose stamped by transforming identity
  PoseStamped pose_in_reference_frame;
  pose_in_reference_frame.frame_ = poseFrame;
  pose_in_reference_frame.stamp_ = time;
  if (!pose_in_reference_frame.applyTransformation(transform_stamped))
  {
    MELO_WARN("[TransformListener] Could not apply transformation to pose '%s'.", poseFrame.c_str());
    return false;
  }

  *poseStamped = pose_in_reference_frame;
  return true;
}

}  // namespace geometry_utils
