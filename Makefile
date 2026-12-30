CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
SOURCES = main.cpp utils.cpp storage.cpp candidate.cpp voter.cpp voting.cpp results.cpp
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = voting
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
clean:
	rm -f $(OBJECTS) $(TARGET)
