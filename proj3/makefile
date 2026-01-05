CXX = g++
CXXFLAGS = -Wall -g
IODIR = ../../proj3_IO/

mytest: mytest.cpp irrigator.o
	$(CXX) $(CXXFLAGS) irrigator.o mytest.cpp -o mytest

driver: driver-1.cpp irrigator.o
	$(CXX) $(CXXFLAGS) irrigator.o driver-1.cpp -o driver

irrigator.o: irrigator.h irrigator.cpp
	$(CXX) $(CXXFLAGS) -c irrigator.cpp

## Test programs.
rundriver:
	./driver
valdriver:
	valgrind -s ./driver
runtest:
	./mytest
valtest:
	valgrind -s ./mytest

submit:
	cp irrigator.h irrigator.cpp mytest.cpp ~/cs341proj/proj3/


clean:
	rm *.o*
	rm vgcore.*


