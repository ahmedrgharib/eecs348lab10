# Makefile Lab 10
# Name: Ahmed Gharib
# KUID: 3127878

CXX = g++
CXXFLAGS = -Wall -std=c++11
TARGET = lab10
all: $(TARGET)
$(TARGET): main.o
	$(CXX) $(CXXFLAGS) main.o -o $(TARGET)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f *.o $(TARGET)
