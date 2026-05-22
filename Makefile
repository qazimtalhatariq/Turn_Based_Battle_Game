CXX = g++
CXXFLAGS = -std=c++17 -Wall -I./include -I./SFML-3.0.2/include
LDFLAGS = -L./SFML-3.0.2/lib -lsfml-graphics -lsfml-window -lsfml-system

SRC_DIR = src
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/Character.cpp $(SRC_DIR)/Game.cpp
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = game.exe

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	del /f /q src\*.o $(TARGET) 2>nul || rm -f src/*.o $(TARGET)

.PHONY: all clean
