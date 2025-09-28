// Copyright 2025 Lina Chishti
#ifndef PHOTOMAGIC_FIBLFSR_HPP_
#define PHOTOMAGIC_FIBLFSR_HPP_

#pragma once

#include <iostream>
#include <string>
#include <vector>

namespace PhotoMagic {
class FibLFSR {
 public:
    explicit FibLFSR(const std::string& seed);
    explicit FibLFSR(unsigned int seed);

    static FibLFSR fromPassword(const std::string& password);

    int step();
    int generate(int k);

friend std::ostream& operator<<(std::ostream&, const FibLFSR& lfsr);

 private:
  std::vector<int> bitContain;
};
}  // namespace PhotoMagic
#endif  // PHOTOMAGIC_FIBLFSR_HPP_