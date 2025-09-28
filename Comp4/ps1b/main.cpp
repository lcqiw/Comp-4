// Copyright 2025 Lina Chishti

#include <iostream>
#include <string>

#include <SFML/Graphics.hpp>
#include "FibLFSR.hpp"
#include "PhotoMagic.hpp"

int main(int argc, char* argv[]) {
  //    ./PhotoMagic -p cat.png cat_encrypted.png 1011011000110110
  //   ./PhotoMagic -p cat.png cat_encrypted.png "ilovecats"

  bool hasSeed = (argc == 4);
  bool hasPassword = (argc == 5 && std::string(argv[1]) == "-p");

  if (!(hasSeed || hasPassword)) {
    std::cerr << "Usage:\n"
              << "  " << argv[0] << " <input.png> <output.png> <binary-seed>\n"
              << "  " << argv[0] << " -p <input.png> <output.png> <password>\n";
    return EXIT_FAILURE;
  }

  bool usePassword = (argc == 5);  // 5 = arguments for password
  std::string input =
      argv[usePassword ? 2 : 1];   // if user pass is right take argv2 otherwise
                                   // take argv1
  std::string output =
      argv[usePassword ? 3 : 2];   // argv3 = output file name in password mode
                                   // argv2 = output file name in binary form
  std::string tail =
      argv[usePassword ? 4 : 3];   // argv4 = password string
                                   // argv3 = 16 bit binary

  // Load input
  sf::Image img;
  if (!img.loadFromFile(input)) {
    std::cerr << "could not open " << input << "\n";
    return EXIT_FAILURE;
  }

  PhotoMagic::FibLFSR lfsr = usePassword
      ? PhotoMagic::FibLFSR::fromPassword(tail)
      : PhotoMagic::FibLFSR(tail);

  // Transform
  PhotoMagic::transform(img, &lfsr);

  if (!img.saveToFile(output)) {
    std::cerr << "Error: could not save " << output << "\n";
  }

  // Show transformed image
  sf::Texture tex;
  tex.loadFromImage(img);
  sf::Sprite sprite(tex);

  sf::RenderWindow win(sf::VideoMode(tex.getSize().x, tex.getSize().y),
                       "Cat");

  while (win.isOpen()) {
    sf::Event e;
    while (win.pollEvent(e)) {
      if (e.type == sf::Event::Closed) {
        win.close();
      }
    }
    win.clear();
    win.draw(sprite);
    win.display();
  }
  return 0;
}
