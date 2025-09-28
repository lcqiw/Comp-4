# Copyright 2025 Lina Chishti
CXX       := g++
CXXFLAGS  := -std=c++20 -Wall -Werror -pedantic -O2

HOMEBREW_PREFIX ?= /opt/homebrew
INCLUDES  ?= -I$(HOMEBREW_PREFIX)/include
LDFLAGS   ?= -L$(HOMEBREW_PREFIX)/lib

BOOST_LIBS := -lboost_unit_test_framework

SRC   := FibLFSR.cpp
HDR   := FibLFSR.hpp
OBJ   := FibLFSR.o

TEST_SRC := test.cpp
TEST_EXE := test

MAIN_SRC := main.cpp
MAIN_EXE := PhotoMagic

LIB := PhotoMagic.a

.PHONY: all clean

all: $(TEST_EXE) $(MAIN_EXE) $(LIB)

$(LIB): $(OBJ)
	ar rcs $@ $^

$(OBJ): $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $(SRC) -o $@

$(TEST_EXE): $(OBJ) $(TEST_SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(OBJ) $(TEST_SRC) -o $@ $(LDFLAGS) $(BOOST_LIBS)

$(MAIN_EXE): $(OBJ) $(MAIN_SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(OBJ) $(MAIN_SRC) -o $@ $(LDFLAGS)

clean:
	rm -f *.o $(TEST_EXE) $(MAIN_EXE) $(LIB)

lint:
	cpplint *.cpp *.hpp