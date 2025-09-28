// Copyright 2025 Lina Chishti
#include "FibLFSR.hpp"

#include <stdexcept>
#include <ostream>
#include <string>

namespace PhotoMagic {

FibLFSR::FibLFSR(const std::string& seed) {
  // must be exactly 16 characters
  if (seed.size() != 16) {
    throw std::invalid_argument("error");
  }

  bitContain.clear();
  bitContain.reserve(16);

  bool has_one = false;

  for (char c : seed) {
    if (c == '0') {
      bitContain.push_back(0);
    } else if (c == '1') {
      bitContain.push_back(1);
      has_one = true;
    } else {
      // any non '0' or '1' is invalid
      throw std::invalid_argument("error");
    }
  }

  if (!has_one) {
    // reject all-zero seed
    throw std::invalid_argument("error");
  }
}

int FibLFSR::step() {
  // XOR taps 0, 2, 3, 5
  int feedback = bitContain[0] ^ bitContain[2] ^ bitContain[3] ^ bitContain[5];

  // shift left, drop leftmost, new bit on right
  bitContain.erase(bitContain.begin());
  bitContain.push_back(feedback);

  // return the output bit
  return feedback;
}

int FibLFSR::generate(int k) {
  if (k < 0) {
    throw std::invalid_argument("k must be non-negative");
  }
  int result = 0;
  for (int i = 0; i < k; ++i) {
    result = (result << 1) | step();
  }
  return result;
}

std::ostream& operator<<(std::ostream& os, const FibLFSR& lfsr) {
  for (int bit : lfsr.bitContain) {
    os << bit;  // print left->right
  }
  return os;
}

}  // namespace PhotoMagic
