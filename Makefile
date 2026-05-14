CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = lab4.exe
SOURCES = Main.cpp Tests.cpp
OBJECTS = Main.o Tests.o

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

Main.o: Main.cpp LazySequence.h Stream.h Statistics.h
	$(CXX) $(CXXFLAGS) -c Main.cpp

Tests.o: Tests.cpp LazySequence.h Stream.h Statistics.h
	$(CXX) $(CXXFLAGS) -c Tests.cpp

clean:
	del *.o $(TARGET)

run: $(TARGET)
	$(TARGET)

.PHONY: all clean run