CXX = g++
CXXFLAGS = -Wall -g
IODIR = ../../proj2_IO/

mytest: mytest.cpp booktree.o
	$(CXX) $(CXXFLAGS) booktree.o mytest.cpp -o mytest

driver: driver.cpp booktree.o
	$(CXX) $(CXXFLAGS) booktree.o driver.cpp -o driver

booktree.o: booktree.h booktree.cpp
	$(CXX) $(CXXFLAGS) -c booktree.cpp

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


