# Test files

This folder contains unit and integration tests for the circuit simulator.

## Running Tests

### Build and run all tests:

```bash
cd build
cmake ..
make
ctest --output-on-failure
```

### Run individual test:

```bash
./test_voltage_divider
./test_series_resistors
```

# Unit Tests

## Test 1: Voltage Divider

**Involved Classes:** Circuit, MNASolver, Resistor, VoltageSource

**Test File:** `test_voltage_divider.cpp`

**Circuit:** 10V source with 1kΩ and 2kΩ resistors in series

**Expected Results:**

- Node 1: 10V (at voltage source)
- Node 2: 6.667V (voltage divider point)
- Current: 3.33 mA

**Results:** ✅ **PASSED** - All voltages and currents match analytical
calculations within 1% tolerance

---

## Test 2: Series Resistors

**Involved Classes:** Circuit, MNASolver, Resistor, VoltageSource

**Test File:** `test_series_resistors.cpp`

**Circuit:** 12V source with 100Ω, 200Ω, and 300Ω resistors in series

**Expected Results:**

- Node 1: 12V (at voltage source)
- Node 2: 10V (after 100Ω)
- Node 3: 6V (after 200Ω)
- Current: 20 mA

**Results:** ✅ **PASSED** - Verifies Ohm's law for series resistance networks
