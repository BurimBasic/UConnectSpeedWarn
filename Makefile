CXX ?= g++
CXXFLAGS ?= -std=c++03 -Wall -Wextra -Werror -pedantic -O2
.PHONY: test clean
test: build/test_core build/synthetic.bin
	./build/test_core
	python3 -m unittest discover -s tests -p 'test_*.py'
build/synthetic.bin: data/synthetic.csv tools/pack_cameras.py
	mkdir -p build
	python3 tools/pack_cameras.py $< $@
build/test_core: src/speedwarn.cpp src/speedwarn.hpp src/camera_db.cpp src/camera_db.hpp tests/test_core.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) src/speedwarn.cpp src/camera_db.cpp tests/test_core.cpp -o $@
clean:
	rm -rf build
.PHONY: demo
demo: build/demo build/synthetic.bin
	./build/demo
build/demo: src/speedwarn.cpp src/speedwarn.hpp src/camera_db.cpp src/camera_db.hpp tools/demo.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) src/speedwarn.cpp src/camera_db.cpp tools/demo.cpp -o $@
