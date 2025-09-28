# PS1: LFSR / PhotoMagic

## Contact
Name: Lina Chishti

Section: 201

Time to Complete: 8 hours


## Description


### Features
Describe the representation you used and why you did things that way as well as any other interesting design decisions you made.

#### Part a
I stored the register as a std::vector<int> with 16 bits going left to right, which made it easy to print and access the right tap positions. For shifting, I just moved everything one spot to the left and put the new feedback bit at the end instead of using erase(), since it’s simpler and faster. My generate(k) builds the result with (value << 1) | step() so the bits pack together correctly. I also check that the seed is exactly 16 characters of 0 or 1 and throw an error if it isn’t or if k is negative. I added operator<< so I can easily print the register, and I turned my code into a static library so the autograder can link to it. My tests cover normal cases, edge cases like generate(0), bad input, and check that two LFSRs with the same seed give the same results.

#### Part b

### Issues
Everything in my program should be working correctly!

### Tests
My Boost unit tests check that the FibLFSR class works as expected. They verify that step() produces the correct first bit and updates the register state correctly, and that generate(k) produces the same result as manually calling step()k times. I made sure generate(0) will return 0 without effecting the state, if seeds are found invali Lastly they check that two LFSRs with the same seed have the output and end in the same position.

### Extra Credit
I added a password to my program. To ecrypte or restore the image you have to use the password "ilovecats".

## Acknowledgements
List all sources of help including the instructor or TAs, classmates, and web pages.
Tutorting helped with my hpp/cpp file and create some tests!

### Credits
List where you got any images or other resources.
http://www.learncpp.com/cpp-tutorial93-overloading-the-io-operators/ 