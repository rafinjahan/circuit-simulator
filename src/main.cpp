

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "App.cpp"
#include "Circuit.hpp"
#include "MNASolver.hpp"
#include "components/Inductor.hpp"
#include "components/VoltageSource.hpp"

int main() {
  App app;
  app.run();
  return 0;
}
