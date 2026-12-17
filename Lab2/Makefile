CXX = g++
CXXFLAGS = -c -Wall -Isrc
TARGET = calc
LIB = libcalculator.a
OBJECTS = src/main.o src/calculator.o
LIB_OBJECTS = src/calculator.o

all: $(LIB) $(TARGET)

$(LIB): $(LIB_OBJECTS)
	ar rcs $@ $^

$(TARGET): src/main.o $(LIB)
	$(CXX) src/main.o -L. -lcalculator -o $@

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(TARGET) $(LIB) $(OBJECTS)

.PHONY: all clean
