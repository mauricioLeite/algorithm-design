CXX = g++
CXXFLAGS = -std=c++17 -Wall -I../ds
LDFLAGS = 

# Source files
DS_SOURCES = ../common/HashLinkedList.cpp
SOURCES = main.cpp $(DS_SOURCES)

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Executable name
TARGET = hashlinkedlist

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run