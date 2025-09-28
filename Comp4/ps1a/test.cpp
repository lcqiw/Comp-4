// Copyright 2025 Lina Chishti
#include <sstream>
#include <string>
#include <stdexcept>

#include "FibLFSR.hpp"

#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE FibLFSRTests
#include <boost/test/unit_test.hpp>

using PhotoMagic::FibLFSR;
// Verify first bit
BOOST_AUTO_TEST_CASE(checkFirstStepAndState) {
  FibLFSR reg("1011011000110110");
  BOOST_REQUIRE_EQUAL(reg.step(), 0);

  std::ostringstream state;
  state << reg;  // must be 'reg', not '1'
  BOOST_REQUIRE_EQUAL(state.str(), "0110110001101100");
}

// generate(k) = manual step
BOOST_AUTO_TEST_CASE(compareGenerateWithManualSteps) {
  FibLFSR manual("1011011000110110");
  FibLFSR autoGen("1011011000110110");

  int builtValue = 0;
  for (int i = 0; i < 4; ++i) {
    builtValue = (builtValue << 1) | manual.step();
  }
  int generatedValue = autoGen.generate(4);

  BOOST_REQUIRE_EQUAL(builtValue, generatedValue);
}

//  generate(0) returns 0 and does not change other bits
BOOST_AUTO_TEST_CASE(zeroGeneratePreservesRegister) {
  FibLFSR reg("1011011000110110");

  std::ostringstream before, after;
  before << reg;
  BOOST_REQUIRE_EQUAL(reg.generate(0), 0);
  after << reg;

  BOOST_REQUIRE_EQUAL(before.str(), after.str());
}
// Print is exactly 16 chars of 0/1
BOOST_AUTO_TEST_CASE(printIs16Bits) {
  FibLFSR reg("1011011000110110");
  std::ostringstream os;
  os << reg;
  BOOST_REQUIRE_EQUAL(os.str().size(), 16u);
  for (char c : os.str()) {
    BOOST_REQUIRE(c == '0' || c == '1');
  }
}

//   generate(16) = valid 16-bit range
BOOST_AUTO_TEST_CASE(generateWithin16BitRange) {
  FibLFSR reg("1011011000110110");
  int result = reg.generate(16);

  BOOST_REQUIRE(result >= 0);
  BOOST_REQUIRE(result <= 0xFFFF);
}


//  two identical seeds must produce identical results and states
BOOST_AUTO_TEST_CASE(duplicateSeedsProduceSameOutput) {
  FibLFSR first("1011011000110110");
  FibLFSR second("1011011000110110");

  int firstOut = first.generate(8);
  int secondOut = second.generate(8);
  BOOST_REQUIRE_EQUAL(firstOut, secondOut);

  std::ostringstream s1, s2;
  s1 << first;
  s2 << second;
  BOOST_REQUIRE_EQUAL(s1.str(), s2.str());
}

