#include <rokubimini_ethercat_cosmo/RokubiminiEthercatCosmo.hpp>

int main(int argc, char **argv) {
    any_node::Nodewrap<rokubimini_ethercat::RokubiminiEthercatCosmo> node(argc, argv, "rokubimini_ethercat_cosmo", 2, true); // use 4 spinner threads
    node.execute(); 
    return 0;
}
