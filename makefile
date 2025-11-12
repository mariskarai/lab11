CXX = g++
CXXFLAGS = -std=c++11 -Wall
TARGET = program
SRCS = lab11.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)