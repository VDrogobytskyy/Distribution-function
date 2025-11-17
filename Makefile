TARGET = main

CXX = g++
CXXFLAGS = -Wall -std=c++17

all: $(TARGET)

$(TARGET): RGR_2.cpp Calculation.cpp Drawing.cpp
	$(CXX) $(CXXFLAGS) RGR_2.cpp Calculation.cpp Drawing.cpp -o $(TARGET)

run: $(TARGET)
	./$(TARGET) $(DATAFILE)

clean:
	rm -f $(TARGET)