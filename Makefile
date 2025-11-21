# Compiler and flags
CXX = g++
CXXFLAGS = -Iinclude -std=c++11 -Wall -Wno-reorder

# Source files
SRCS = src/main.cpp src/rsa.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)

# Executable name
TARGET = rsa-crt

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
