#ifndef NETLIST_CLASS_HPP
#define NETLIST_CLASS_HPP

#include <string>

#include "Types.hpp"

struct Netlist {
  std::vector<Component> comps;
  bool load(const std::string& path);
  bool save(const std::string& path) const;
};

#endif