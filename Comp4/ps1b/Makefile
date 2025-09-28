CXX = g++
CXXFLAGS = -std=c++17 -Wall -Werror -pedantic -g

LIB = PhotoMagic.a
APP = PhotoMagic
TEST = test

all: $(APP) $(TEST)

$(APP): main.o $(LIB)
	$(CXX) $(CXXFLAGS) -o $@ main.o $(LIB) -lsfml-graphics -lsfml-window -lsfml-system

$(TEST): test.o $(LIB)
	$(CXX) $(CXXFLAGS) -o $@ test.o $(LIB) -lsfml-graphics -lsfml-window -lsfml-system -lboost_unit_test_framework

$(LIB): PhotoMagic.o FibLFSR.o
	ar rcs $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o $(APP) $(TEST) $(LIB)

lint:
	cpplint *.cpp *.hpp