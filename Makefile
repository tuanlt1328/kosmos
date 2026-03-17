INCLUDES := $(shell python3 -m pybind11 --includes)
EXTENSION := $(shell python3 -m pybind11 --extension-suffix)
LIB_PATH=physics

lib:
	g++ -O3 -Wall -shared -std=c++11 -fPIC $(INCLUDES) $(LIB_PATH)/src/*.cpp -o $(LIB_PATH)/cpp$(EXTENSION)

run:
	python main.py

clean:
	rm -f $(LIB_PATH)/*$(EXTENSION)

all: lib run