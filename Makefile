CXX = g++
CXXFLAGS = -std=c++17 -pthread -Wall

TARGET = log_processor
SRC = main.cpp

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
