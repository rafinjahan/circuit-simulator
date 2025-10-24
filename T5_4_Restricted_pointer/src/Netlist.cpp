#ifndef NETLIST_CLASS_CPP
#define NETLIST_CLASS_CPP

#include "Netlist.hpp"

#include <fstream>
#include <sstream>
static std::string toLine(const Component& c) {
  std::ostringstream o;
  o << c.name << "," << (int)c.type << "," << c.n1 << "," << c.n2 << ","
    << c.value << "," << c.phaseDeg;
  return o.str();
}
bool Netlist::save(const std::string& path) const {
  std::ofstream f(path);
  if (!f) return false;
  for (auto& c : comps) f << toLine(c) << "\n";
  return true;
}
bool Netlist::load(const std::string& path) {
  std::ifstream f(path);
  if (!f) return false;
  comps.clear();
  std::string line, tok;
  while (std::getline(f, line)) {
    if (line.empty() || line[0] == ';') continue;
    std::stringstream ss(line);
    Component c;
    int t;
    std::getline(ss, c.name, ',');
    std::getline(ss, tok, ',');
    t = std::stoi(tok);
    c.type = (CompType)t;

    std::getline(ss, tok, ',');
    c.n1 = std::stoi(tok);
    std::getline(ss, tok, ',');
    c.n2 = std::stoi(tok);
    std::getline(ss, tok, ',');
    c.value = std::stod(tok);
    std::getline(ss, tok, ',');
    c.phaseDeg = tok.empty() ? 0.0 : std::stod(tok);
    comps.push_back(c);
  }
  return true;
}

#endif