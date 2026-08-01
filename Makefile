CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O3 -Iinclude

SRC = src/SocialNetworkBackend.cpp main.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = social_network

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) src/*.o *.o

run: all
	./$(TARGET)
