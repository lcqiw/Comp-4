# PS1: LFSR / PhotoMagic

## Contact
Name: Lina Chishti

Section: 201

Time to Complete: 8-9 hours


## Description
PhotoMagic is a  program that encrypts and decrypts images using a 16-bit FLS. Each pixel’s red, green, and blue values are XORed with pseudorandom bits converted into a seed. Because XOR is reversible, running the program again with the same seed or password restores the original image.

### Features

#### Part a
I stored the register as a std::vector<int> with 16 bits going left to right, which made it easy to print and access the right tap positions. For shifting, I just moved everything one spot to the left and put the new feedback bit at the end instead of using erase(), since it’s simpler and faster. My generate(k) builds the result with (value << 1) | step() so the bits pack together correctly. I also check that the seed is exactly 16 characters of 0 or 1 and throw an error if it isn’t or if k is negative. I added operator<< so I can easily print the register, and I turned my code into a static library so the autograder can link to it. My tests cover normal cases, edge cases like generate(0), bad input, and check that two LFSRs with the same seed give the same results.

#### Part b
The project includes a static library for the LFSR, a Boost test suite for correctness, and an SFML interface to load, display, and save transformed images. It also features error handling for invalid inputs and a Makefile forbuildign and cleaning. 

### Issues
Honestly My code kept crashing turns out My FiblFSR.cpp and FibLfsr.hpp were not connected properly so I had to completely rethink it all, so that is why my ps1a is completely different from ps1b.

### Tests
My Boost unit tests check that the FibLFSR class works as expected. They verify that step() produces the correct first bit and updates the register state correctly, and that generate(k) produces the same result as manually calling step()k times. The tests also confirm that generate(0) returns 0 without changing the state, that invalid seed strings throw exceptions, and that generate(16) stays within the range of a 16-bit number. Lastly they check that two LFSRs with the same seed produce identical outputs and end in the same position.

### Extra Credit
I also added a password feature to my program. To encrypt an image, you run the program in password mode and type "ilovecats" in the terminal. Using the same password again will decrypt the image back to its original form. This works because the XOR transformation is reversible when the same seed or password is applied.

## Acknowledgements

Tutoring helped with my hpp/cpp file and create some tests! I was there for hours. Used the resources listed in the pdf to complete the Makefile

### Credits
List where you got any images or other resources.
http://www.learncpp.com/cpp-tutorial93-overloading-the-io-operators/ 
