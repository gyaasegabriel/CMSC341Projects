CXX = g++
CXXFLAGS = -Wall -g
IODIR = ../../proj0_IO/

mytest: mytest.cpp railroad.o
	$(CXX) $(CXXFLAGS) railroad.o mytest.cpp -o mytest

driver: driver.cpp railroad.o
	$(CXX) $(CXXFLAGS) railroad.o driver.cpp -o driver

railroad.o: railroad.h railroad.cpp
	$(CXX) $(CXXFLAGS) -c railroad.cpp

## Test programs.
rundriver:
	./driver
valdriver:
	valgrind -s ./driver
runtest:
	./mytest
valtest:
	valgrind -s ./mytest

clean:
	rm *.o*
	rm *~


