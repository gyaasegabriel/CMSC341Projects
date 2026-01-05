CXX = g++
CXXFLAGS = -Wall -g
IODIR = ../../proj0_IO/

mytest: mytest.cpp checkers.o
	$(CXX) $(CXXFLAGS) checkers.o mytest.cpp -o mytest

driver: driver.cpp checkers.o
	$(CXX) $(CXXFLAGS) checkers.o driver.cpp -o driver

checkers.o: checkers.h checkers.cpp
	$(CXX) $(CXXFLAGS) -c checkers.cpp

## Test programs.
rundriver:
	./driver
valdriver:
	valgrind ./driver
runtest:
	./mytest
valtest:
	valgrind ./mytest

clean:
	rm *.o*
	rm *~
