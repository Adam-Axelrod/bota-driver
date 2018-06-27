#include <rokubimini_ethercat_cosmo/RokubiminiEthercatCosmo.hpp>

int main(int argc, char **argv) {
    any_node::Nodewrap<rokubimini_ethercat::RokubiminiEthercatCosmo> node(argc, argv, "rokubimini_ethercat_cosmo", true, 0.01, 2); // use 4 spinner threads
    node.execute(90); // 90=priority of the thread calling the update(..) function (if any)
    // execute blocks until the node was requested to shut down (after reception of a signal (e.g. SIGINT) or after calling the any_node::Node::shutdown() function)
    return 0;
}
