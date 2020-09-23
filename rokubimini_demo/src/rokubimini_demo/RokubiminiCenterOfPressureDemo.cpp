#include "ros/ros.h"
#include "geometry_msgs/WrenchStamped.h"
#include "geometry_msgs/PointStamped.h"

#include <sstream>

geometry_msgs::WrenchStamped wrench, bias;

void wrenchCallback(const geometry_msgs::WrenchStamped::ConstPtr& msg)
{
//  if (bias.wrench.force.x == 0.0)
//  {
//    bias.wrench.force.x = msg->wrench.force.x;
//    bias.wrench.force.y = msg->wrench.force.y;
//    bias.wrench.force.z = msg->wrench.force.z;
//    bias.wrench.torque.x = msg->wrench.torque.x;
//    bias.wrench.torque.y = msg->wrench.torque.y;
//    bias.wrench.torque.z = msg->wrench.torque.z;
//  }
//  else
//  {
//    wrench.wrench.force.x = msg->wrench.force.x - bias.wrench.force.x;
//    wrench.wrench.force.y = msg->wrench.force.y - bias.wrench.force.y;
//    wrench.wrench.force.z = msg->wrench.force.z - bias.wrench.force.z;
//    wrench.wrench.torque.x = msg->wrench.torque.x - bias.wrench.torque.x;
//    wrench.wrench.torque.y = msg->wrench.torque.y - bias.wrench.torque.y;
//    wrench.wrench.torque.z = msg->wrench.torque.z - bias.wrench.torque.z;
//  }
  
wrench.wrench.force.x = msg->wrench.force.x;
wrench.wrench.force.y = msg->wrench.force.y;
wrench.wrench.force.z = msg->wrench.force.z;
wrench.wrench.torque.x = msg->wrench.torque.x;
wrench.wrench.torque.y = msg->wrench.torque.y;
wrench.wrench.torque.z = msg->wrench.torque.z;

}

int main(int argc, char **argv)
{
  /**
   * The ros::init() function needs to see argc and argv so that it can perform
   * any ROS arguments and name remapping that were provided at the command line.
   * For programmatic remappings you can use a different version of init() which takes
   * remappings directly, but for most command-line programs, passing argc and argv is
   * the easiest way to do it.  The third argument to init() is the name of the node.
   *
   * You must call one of the versions of ros::init() before using any other
   * part of the ROS system.
   */
  ros::init(argc, argv, "rokubimini_COP_demo");

  /**
   * NodeHandle is the main access point to communications with the ROS system.
   * The first NodeHandle constructed will fully initialize this node, and the last
   * NodeHandle destructed will close down the node.
   */
  ros::NodeHandle n;

  ros::Subscriber sub = n.subscribe("/rokubimini_cosmo/readings/wrench", 1000, wrenchCallback);
  ros::Publisher point_pub = n.advertise<geometry_msgs::PointStamped>("/rokubimini_cosmo/cop", 1000);

  ros::Rate loop_rate(10);

  /**
   * A count of how many messages we have sent. This is used to create
   * a unique string for each message.
   */
  int count = 0;
  while (ros::ok())
  {
    /**
     * This is a message object. You stuff it with data, and then publish it.
     */
    geometry_msgs::PointStamped pointStamped;

    //double Fx = wrench.wrench.force.x ;
    //double Fy = wrench.wrench.force.y ;
    double Fz = wrench.wrench.force.z ;
    double Tx = wrench.wrench.torque.x;
    double Ty = wrench.wrench.torque.y;
    //double Tz = wrench.wrench.torque.z;

    pointStamped.header.frame_id = "/map";
//    pointStamped.point.x = (Fx*Tx)/(2*Fy*Fz) - Ty/(2*Fz) + Tz/(2*Fy);
//    pointStamped.point.y = (Fy*Ty)/(2*Fz*Fx) + Tz/(2*Fx) + Tx/(2*Fz);
//    pointStamped.point.z = (Fz*Tz)/(2*Fx*Fy) - Tx/(2*Fy) + Ty/(2*Fx);

    pointStamped.point.x = -Ty/Fz;
    pointStamped.point.y = Tx/Fz;
    pointStamped.point.z = 0;


    point_pub.publish(pointStamped);

    ros::spinOnce();

    loop_rate.sleep();
    ++count;
  }


  return 0;
}