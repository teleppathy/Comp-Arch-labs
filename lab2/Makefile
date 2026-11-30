CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
AR = ar
ARFLAGS = rcs

TARGET = calc_app
LIB = libcalculator.a

all: $(TARGET)

$(TARGET): main.o $(LIB)
	$(CXX) $(CXXFLAGS) main.o -L. -lcalculator -o $(TARGET)

$(LIB): calculator.o
	$(AR) $(ARFLAGS) $(LIB) calculator.o

main.o: main.cpp calculator.h
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

calculator.o: calculator.cpp calculator.h
	$(CXX) $(CXXFLAGS) -c calculator.cpp -o calculator.o

clean:
	rm -f *.o $(LIB) $(TARGET)

.PHONY: all clean


