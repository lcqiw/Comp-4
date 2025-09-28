// Copyright 2025 Lina Chishti
// FibLFSR.hpp (snippet)
#ifndef PHOTOMAGIC_FIBLFSR_HPP_
#define PHOTOMAGIC_FIBLFSR_HPP_

#include <cstdint>
#include <iosfwd>
#include <string>

namespace PhotoMagic {

class FibLFSR {
 public:
  explicit FibLFSR(const std::string& seed);
  int step();
  int generate(int k);
  static FibLFSR fromPassword(const std::string& password);

  friend std::ostream& operator<<(std::ostream& os, const FibLFSR& lfsr);

 private:
  std::uint16_t reg_{0};
};

std::ostream& operator<<(std::ostream& os, const FibLFSR& lfsr);

}  // namespace PhotoMagic

#endif  // PHOTOMAGIC_FIBLFSR_HPP_
