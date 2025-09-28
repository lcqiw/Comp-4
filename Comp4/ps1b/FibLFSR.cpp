// Copyright 2025 Lina Chishti

#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>

#include "FibLFSR.hpp"

namespace PhotoMagic {

namespace {
constexpr int kWidth = 16;
// Convert a 16-bit value to a 16-char
std::string SeedFromU16(std::uint16_t v) {
  std::string s(kWidth, '0');
  for (int i = 0; i < kWidth; ++i) {
    s[i] = ((v >> (kWidth - 1 - i)) & 1u) ? '1' : '0';
  }
  return s;
}
}  // namespace

FibLFSR::FibLFSR(const std::string& seed) {
  if (seed.size() != kWidth) {
    throw std::invalid_argument("seed must be 16 bits");
  }
  std::uint32_t value = 0;
  for (char c : seed) {
    if (c != '0' && c != '1') {
      throw std::invalid_argument("seed must be only 0 or 1");
    }
    value = (value << 1) | (c == '1' ? 1u : 0u);
  }
  reg_ = static_cast<std::uint16_t>(value);
}

int FibLFSR::step() {
  // taps at bit positions 15, 13, 12, 10
  const int b15 = (reg_ >> 15) & 1u;
  const int b13 = (reg_ >> 13) & 1u;
  const int b12 = (reg_ >> 12) & 1u;
  const int b10 = (reg_ >> 10) & 1u;

  const int feedback = b15 ^ b13 ^ b12 ^ b10;

  const std::uint32_t shifted =
      (static_cast<std::uint32_t>(reg_) << 1) & 0xFFFFu;
  reg_ = static_cast<std::uint16_t>(shifted | static_cast<std::uint32_t>(feedback));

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

FibLFSR FibLFSR::fromPassword(const std::string& password) {
  std::uint32_t total = 0;
  for (unsigned char c : password) {
    total = (total + static_cast<std::uint32_t>(c)) & 0xFFFFu;  // mod 2^16
  }
  if (total == 0) total = 1;  // avoid all-zero seed
  return FibLFSR(SeedFromU16(static_cast<std::uint16_t>(total)));
}

std::ostream& operator<<(std::ostream& os, const FibLFSR& lfsr) {
  for (int i = 15; i >= 0; --i) {
    os << ((lfsr.reg_ >> i) & 1u);
  }
  return os;
}

}  // namespace PhotoMagic
