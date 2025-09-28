// Copyright 2025 Lina Chishti

#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE FibLFSRTests

#include <sstream>
#include <string>
#include <stdexcept>

#include "FibLFSR.hpp"
#include <boost/test/unit_test.hpp>

using PhotoMagic::FibLFSR;

// Verify first bit and next state
BOOST_AUTO_TEST_CASE(checkFirstStepAndState) {
    FibLFSR reg("1011011000110110");
    BOOST_REQUIRE_EQUAL(reg.step(), 0);

    std::ostringstream state;
    state << reg;
    BOOST_REQUIRE_EQUAL(state.str(), "0110110001101100");
}

// generate(k)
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

// generate(0) returns 0 and preserves the register
BOOST_AUTO_TEST_CASE(zeroGeneratePreservesRegister) {
    FibLFSR reg("1011011000110110");

    std::ostringstream before, after;
    before << reg;
    BOOST_REQUIRE_EQUAL(reg.generate(0), 0);
    after << reg;

    BOOST_REQUIRE_EQUAL(before.str(), after.str());
}

// Invalid seeds throw
BOOST_AUTO_TEST_CASE(invalidSeedThrows) {
    BOOST_REQUIRE_THROW(FibLFSR("1010"), std::invalid_argument);
    BOOST_REQUIRE_THROW(FibLFSR("10110110x0110110"), std::invalid_argument);
}

// generate(16) is within 16-bit range
BOOST_AUTO_TEST_CASE(generateWithin16BitRange) {
    FibLFSR reg("1011011000110110");
    int result = reg.generate(16);

    BOOST_REQUIRE(result >= 0);
    BOOST_REQUIRE(result <= 0xFFFF);
}


