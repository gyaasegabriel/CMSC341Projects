CXX = g++
CXXFLAGS = -Wall -g
IODIR = ../../proj4_IO/

mytest: mytest.cpp cache.o
	$(CXX) $(CXXFLAGS) cache.o mytest.cpp -o mytest

driver: driver.cpp cache.o
	$(CXX) $(CXXFLAGS) cache.o driver.cpp -o driver

cache.o: cache.h cache.cpp
	$(CXX) $(CXXFLAGS) -c cache.cpp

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
	cp cache.h cache.cpp mytest.cpp ~/cs341proj/proj4/

checksubmit:
	ls ~/cs341proj/proj4/


clean:
	rm *.o*
	rm vgcore.*


