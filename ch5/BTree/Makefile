CXX = g++
CXXFLAGS = -std=c++17 -Wall -I../ds
CXXFLAGS_DEBUG = -std=c++17 -Wall -I../ds -g -O0 -DDEBUG
LDFLAGS = 

# Source files
DS_SOURCES = ../common/BTree.cpp
SOURCES = main.cpp $(DS_SOURCES)

# Object files
OBJECTS = $(SOURCES:.cpp=.o)
OBJECTS_DEBUG = $(SOURCES:.cpp=_debug.o)

# Executable name
TARGET = BTree
TARGET_DEBUG = BTree_debug

all: $(TARGET)

debug: $(TARGET_DEBUG)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

$(TARGET_DEBUG): $(OBJECTS_DEBUG)
	$(CXX) $(OBJECTS_DEBUG) -o $(TARGET_DEBUG) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%_debug.o: %.cpp
	$(CXX) $(CXXFLAGS_DEBUG) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET) $(OBJECTS_DEBUG) $(TARGET_DEBUG)

run: $(TARGET)
	./$(TARGET)

run-debug: $(TARGET_DEBUG)
	./$(TARGET_DEBUG)

.PHONY: all clean run