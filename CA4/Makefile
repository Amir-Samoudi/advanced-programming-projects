# Compiler
CXX = g++ -g -std=c++20

FILES = build/main.o build/Worker.o build/Car.o build/WashStage.o build/CarWash.o build/IOHandler.o
EXE = CarWashManager

all: $(EXE)

$(EXE): $(FILES)
	$(CXX) $^ -o $@

build/Worker.o : src/Worker.cpp src/Worker.hpp src/Constants.hpp
	$(CXX) -c $< -o $@

build/Car.o: src/Car.cpp src/Car.hpp src/Constants.hpp
	$(CXX) -c $< -o $@

build/WashStage.o: src/WashStage.cpp src/WashStage.hpp src/Constants.hpp src/Car.hpp src/Worker.hpp 
	$(CXX) -c $< -o $@

build/CarWash.o: src/CarWash.cpp src/CarWash.hpp src/Constants.hpp src/Car.hpp src/Worker.hpp
	$(CXX) -c $< -o $@

build/IOHandler.o: src/IOHandler.cpp src/IOHandler.hpp src/Constants.hpp src/CarWash.hpp
	$(CXX) -c $< -o $@

build/main.o: src/main.cpp src/IOHandler.hpp
	$(CXX) -c $< -o $@


.PHONY: all clean

clean:
	rm -f $(FILES) $(EXE)

