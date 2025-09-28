// Copyright 2025 Lina Chishti

#include "PhotoMagic.hpp"
#include "FibLFSR.hpp"

namespace PhotoMagic {

namespace {

// XOR 8-bit color
sf::Uint8 applyXor(sf::Uint8 color, int randomBits) {
  return static_cast<sf::Uint8>(color ^ (randomBits & 0xFF));
}

}  // namespace

void transform(sf::Image& image, FibLFSR* lfsr) {
  // get image dimensions
  sf::Vector2u size = image.getSize();
  unsigned int width = size.x;
  unsigned int height = size.y;

  for (unsigned int y = 0; y < height; ++y) {
    for (unsigned int x = 0; x < width; ++x) {
      sf::Color px = image.getPixel(x, y);

      // Generate random bits
      px.r = applyXor(px.r, lfsr->generate(8));
      px.g = applyXor(px.g, lfsr->generate(8));
      px.b = applyXor(px.b, lfsr->generate(8));

      image.setPixel(x, y, px);
    }
  }
}

}  // namespace PhotoMagic
