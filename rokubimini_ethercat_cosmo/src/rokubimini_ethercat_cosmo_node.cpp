#include <rokubimini_ethercat_cosmo/RokubiminiEthercatCosmo.hpp>

int main(int argc, char **argv) {
  any_node::Nodewrap<rokubimini_ethercat_cosmo::RokubiminiEthercatCosmo> node(argc, argv, "rokubimini_ethercat_cosmo", 2, true);
  return static_cast<int>(!node.execute());
}
