#include <rokubimini_ethercat_ros/rokubimini_ethercat_ros.hpp>

int main(int argc, char **argv) {
    any_node::Nodewrap<rokubimini_ethercat::rokubimini_ethercat_ros_node> node(argc, argv,"rokubimini_ethercat", true, 0.1, 4); // use 4 spinner threads
    node.execute(90); // 90=priority of the thread calling the update(..) function (if any)
    // execute blocks until the node was requested to shut down (after reception of a signal (e.g. SIGINT) or after calling the any_node::Node::shutdown() function)
    return 0;
}
