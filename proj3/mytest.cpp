#include "irrigator.h"
#include <math.h>
#include <algorithm>
#include <random>
#include <vector>
#include <stack>
using namespace std;

/********************************************
 ** File: mytest.cpp
 ** Project: CMSC 341, Project 3 Fall 2025
 ** Author: Gabriel Gyaase
 ** Date: 11/3/2025
 ** Section: 3
 ** Email: ggyaase1@umbc.edu
 **
 ** This file will be where I perform multiple
 ** tests for normal, edge and error cases to
 ** ensure that the region and irrigator classes
 ** I created worked properly.
 ********************************************/

enum RANDOM {UNIFORMINT, UNIFORMREAL, NORMAL, SHUFFLE};
class Random {
public:
    Random(){}
    Random(int min, int max, RANDOM type=UNIFORMINT, int mean=50, int stdev=20) : m_min(min), m_max(max), m_type(type)
    {
        if (type == NORMAL){
            //the case of NORMAL to generate integer numbers with normal distribution
            m_generator = mt19937(m_device());
            //the data set will have the mean of 50 (default) and standard deviation of 20 (default)
            //the mean and standard deviation can change by passing new values to constructor 
            m_normdist = normal_distribution<>(mean,stdev);
        }
        else if (type == UNIFORMINT) {
            //the case of UNIFORMINT to generate integer numbers
            // Using a fixed seed value generates always the same sequence
            // of pseudorandom numbers, e.g. reproducing scientific experiments
            // here it helps us with testing since the same sequence repeats
            m_generator = mt19937(10);// 10 is the fixed seed value
            m_unidist = uniform_int_distribution<>(min,max);
        }
        else if (type == UNIFORMREAL) { //the case of UNIFORMREAL to generate real numbers
            m_generator = mt19937(10);// 10 is the fixed seed value
            m_uniReal = uniform_real_distribution<double>((double)min,(double)max);
        }
        else { //the case of SHUFFLE to generate every number only once
            m_generator = mt19937(m_device());
        }
    }
    void setSeed(int seedNum){
        // we have set a default value for seed in constructor
        // we can change the seed by calling this function after constructor call
        // this gives us more randomness
        m_generator = mt19937(seedNum);
    }
    void init(int min, int max){
        m_min = min;
        m_max = max;
        m_type = UNIFORMINT;
        m_generator = mt19937(10);// 10 is the fixed seed value
        m_unidist = uniform_int_distribution<>(min,max);
    }
    void getShuffle(vector<int> & array){
        // this function provides a list of all values between min and max
        // in a random order, this function guarantees the uniqueness
        // of every value in the list
        // the user program creates the vector param and passes here
        // here we populate the vector using m_min and m_max
        for (int i = m_min; i<=m_max; i++){
            array.push_back(i);
        }
        shuffle(array.begin(),array.end(),m_generator);
    }

    void getShuffle(int array[]){
        // this function provides a list of all values between min and max
        // in a random order, this function guarantees the uniqueness
        // of every value in the list
        // the param array must be of the size (m_max-m_min+1)
        // the user program creates the array and pass it here
        vector<int> temp;
        for (int i = m_min; i<=m_max; i++){
            temp.push_back(i);
        }
        shuffle(temp.begin(), temp.end(), m_generator);
        vector<int>::iterator it;
        int i = 0;
        for (it=temp.begin(); it != temp.end(); it++){
            array[i] = *it;
            i++;
        }
    }

    int getRandNum(){
        // this function returns integer numbers
        // the object must have been initialized to generate integers
        int result = 0;
        if(m_type == NORMAL){
            //returns a random number in a set with normal distribution
            //we limit random numbers by the min and max values
            result = m_min - 1;
            while(result < m_min || result > m_max)
                result = m_normdist(m_generator);
        }
        else if (m_type == UNIFORMINT){
            //this will generate a random number between min and max values
            result = m_unidist(m_generator);
        }
        return result;
    }

    double getRealRandNum(){
        // this function returns real numbers
        // the object must have been initialized to generate real numbers
        double result = m_uniReal(m_generator);
        // a trick to return numbers only with two deciaml points
        // for example if result is 15.0378, function returns 15.03
        // to round up we can use ceil function instead of floor
        result = floor(result*100.0)/100.0;
        return result;
    }

    string getRandString(int size){
        // the parameter size specifies the length of string we ask for
        // to use ASCII char the number range in constructor must be set to 97 - 122
        // and the Random type must be UNIFORMINT (it is default in constructor)
        string output = "";
        for (int i=0;i<size;i++){
            output = output + (char)getRandNum();
        }
        return output;
    }
    
    int getMin(){return m_min;}
    int getMax(){return m_max;}
    private:
    int m_min;
    int m_max;
    RANDOM m_type;
    random_device m_device;
    mt19937 m_generator;
    normal_distribution<> m_normdist;//normal distribution
    uniform_int_distribution<> m_unidist;//integer uniform distribution
    uniform_real_distribution<double> m_uniReal;//real uniform distribution

};

class Tester{
public:
  // Test function declarations
  // Insertion (Min-Heap)
  bool minHeapInsertionTest();
  // Insertion (Max-Heap)
  bool maxHeapInsertionTest();
  // Deletion (Min-Heap)
  bool minHeapDeletionTest();
  // Deletion (Max-Heap)
  bool maxHeapDeletionTest();
  // Helper Function to Ensure Heap properties
  bool traverseHeap(Crop* root, prifn_t priorFunc, int toBeat, bool moreThan);
  // NPL Check (Leftist Heap)
  bool nplPropertyCheck();
  bool nplCheck(Crop* root);
  // Priority Function Restructure Check
  bool priorityRestructureTest();
  // Merge Queue (Normal Case)
  bool mergeQueueNormalCase();
  // Merge Queue with Empty Starting Queue (Edge Case)
  bool mergeQueueEdgeCase();
  // Copy Constructor Normal Case
  bool copyConstructorNormalCase();
  // Helper function to confirm copying over.
  int findMatchingValues(Crop* root, Crop array[]);
  // Copy Constructor Edge Case
  bool copyConstructorEdgeCase();
  // Assignment Operator Normal Case
  bool assignmentOperatorNormalCase();
  // Assignment Operator Edge Case
  bool assignmentOperatorEdgeCase();
  // Out of Range Error Check
  bool outOfRangeErrorTest();
  // Domain Error Check
  bool domainErrorTest();
  // Helps display results.
  void showResult(string test, bool result);
private:
};

int priorityFn1(const Crop &crop);// works with a MAXHEAP
int priorityFn2(const Crop &crop);// works with a MINHEAP

// Name: minHeapInsertionTest()
// Description: Inserts 300 Crops into a Region and confirm its a minHeap.
// Preconditions: None
// Postconditions: Should Return true.
bool Tester::minHeapInsertionTest(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    Region aRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    for (int i=0;i<300;i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), \
        moistureGen.getRandNum(), timeGen.getRandNum(), typeGen.getRandNum());
        aRegion.insertCrop(aCrop);
    }
    int minPrior = aRegion.m_priorFunc(*aRegion.m_heap);
    return traverseHeap(aRegion.m_heap, aRegion.m_priorFunc, minPrior, false);
}

// Name:
// Description:
// Preconditions: None
// Postconditions: Should return true.
bool Tester::maxHeapInsertionTest(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    Region aRegion(priorityFn1, MAXHEAP, LEFTIST, regionGen.getRandNum());
    for (int i = 0; i < 300; i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), \
        moistureGen.getRandNum(), timeGen.getRandNum(), typeGen.getRandNum());
        aRegion.insertCrop(aCrop);
    }
    int maxPrior = aRegion.m_priorFunc(*aRegion.m_heap);
    return traverseHeap(aRegion.m_heap, aRegion.m_priorFunc, maxPrior, true);
}

// Name: traverseHeap()
// Description: Tests minHeap/maxHeap properties
// Preconditions: None
// Postconditions: Should return true.
bool Tester::traverseHeap(Crop* root, prifn_t priorFunc, int toBeat, \
    bool moreThan){
    if (!root){
        return true;
    }
    if (!moreThan){
        // MinHeap
        if (priorFunc(*root) < toBeat){
            return false;
        }
        return ((traverseHeap(root->m_left, priorFunc, toBeat, false))\
              &&(traverseHeap(root->m_right, priorFunc, toBeat, false)));
    } else {
        // MaxHeap
        if (priorFunc(*root) > toBeat){
            return false;
        }
        return ((traverseHeap(root->m_left, priorFunc, toBeat, true))\
              &&(traverseHeap(root->m_right, priorFunc, toBeat, true)));
    }
}

// Name: minHeapDeletionTest()
// Description: Tests minHeap properties
// Preconditions: None
// Postconditions: Should return true
bool Tester::minHeapDeletionTest(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    Region aRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    int highestPriority = 0;
    for (int i = 0; i < 300; i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), moistureGen.getRandNum(), \
        timeGen.getRandNum(), typeGen.getRandNum());
        aRegion.insertCrop(aCrop);
    }
    for (int i = 0; i < 299; i++){
        highestPriority = aRegion.m_priorFunc(*aRegion.m_heap);
        Crop nextCrop = aRegion.getNextCrop();
        if (aRegion.m_priorFunc(nextCrop) < highestPriority){
            return false;
        }
    }
    return true;
}

// Name: maxHeapDeletionTest()
// Description: Tests max heap propertise of m_heap
// Preconditions: None
// Postconditions: Should return true.
bool Tester::maxHeapDeletionTest(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    Region aRegion(priorityFn1, MAXHEAP, LEFTIST, regionGen.getRandNum());
    int highestPriority = 0;
    for (int i = 0;i<300;i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), moistureGen.getRandNum(), \
        timeGen.getRandNum(), typeGen.getRandNum());
        aRegion.insertCrop(aCrop);
    }
    // Loop that stores the current greatest priority value, then delete it.
    // Checks the new head's priority value.
    // If it's less than m_heap, keep going. Otherwise, return false.
    // If it gets past all values without returning false, return true.
    for (int i = 0; i < 299; i++){
        highestPriority = aRegion.m_priorFunc(*aRegion.m_heap);
        Crop nextCrop = aRegion.getNextCrop();
        if (aRegion.m_priorFunc(nextCrop) > highestPriority){
            return false;
        }
    }
    return true;
}

// Name: nplPropertyCheck()
// Description: Tests NPL property of my heaps
// Preconditions: None
// Postconditions: Should return true.
bool Tester::nplPropertyCheck(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    Region aRegion(priorityFn1, MINHEAP, LEFTIST, regionGen.getRandNum());
    for (int i = 0; i < 300; i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), moistureGen.getRandNum(), \
        timeGen.getRandNum(), typeGen.getRandNum());
        aRegion.insertCrop(aCrop);
    }
    return nplCheck(aRegion.m_heap);
}

// Name: nplCheck()
// Description: Verifies NPL Values
// Preconditions: None
// Postconditions: Verifies NPL Values
bool Tester::nplCheck(Crop* root){
    if (!root){
        // If the root doesn't exist, return 0.
        return true;
    }
    if ((!root->m_left) || (!root->m_right)){
        // If it doesn't have both children, NPL = 0;
        return (root->m_npl == 0);
    }
    // Otherwise, the NPL is the number of nodes/edges it takes to get to null.
    return (root->m_npl == \
        (std::min(root->m_left->m_npl, root->m_right->m_npl)) + 1);
}

// Name: priorityRestructureTest()
// Description: Tests heap restructuring.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::priorityRestructureTest(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    Region aRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    for (int i=0;i<300;i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), moistureGen.getRandNum(), \
        timeGen.getRandNum(), typeGen.getRandNum());
        aRegion.insertCrop(aCrop);
    }
    aRegion.setPriorityFn(priorityFn1, MAXHEAP);
    // If it changes from minHeap to maxHeap, it must follow max heap characteristics.
    int maxPrior = aRegion.m_priorFunc(*aRegion.m_heap);
    return traverseHeap(aRegion.m_heap, aRegion.m_priorFunc, maxPrior, true);
}

// Name: mergeQueueNormalCase
// Description: Tests merging between two heaps
// Preconditions: None
// Postconditions: Should return true.
bool Tester::mergeQueueNormalCase(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    // Merge two normal heaps.
    Region aRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    for (int i = 0; i < 300; i++){
      Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), \
        moistureGen.getRandNum(), MINTIME, typeGen.getRandNum());
      aRegion.insertCrop(aCrop);
    }
    Region bRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    for (int i = 0; i < 300; i++){
      Crop bCrop(idGen.getRandNum(), temperatureGen.getRandNum(), \
        moistureGen.getRandNum(), MAXTIME, typeGen.getRandNum());
      bRegion.insertCrop(bCrop);
    }
    aRegion.mergeWithQueue(bRegion);
    if ((aRegion.m_size == 600) && (bRegion.m_size == 0)){
        return true;
    }
    return false;
}

// Name: mergeQueueEdgeCase()
// Description: Tests mergiing between two empty heaps
// Preconditions: None
// Postconditions: Should return true.
bool Tester::mergeQueueEdgeCase(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    // Merge two empty heaps
    // How do I know if it worked or not?
    Region aRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    Region bRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    aRegion.mergeWithQueue(bRegion);
    if ((aRegion.m_size == 0) && (bRegion.m_size == 0)){
        return true;
    } else {
        return false;
    }
    
}

// Name: copyConstructorNormalCase
// Description: Tests copy constructor for two different Regions.
// Preconditions: None
// Postconditions: Should return true
bool Tester::copyConstructorNormalCase(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    Region aRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    Crop originalArray[300];
    for (int i = 0; i < 300; i++){
      Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), moistureGen.getRandNum(), \
		 timeGen.getRandNum(), typeGen.getRandNum());
      originalArray[i] = aCrop;
      aRegion.insertCrop(aCrop);
    }
    // Make a new heap based on aRegion's values.
    Region bRegion = Region(aRegion);
    // Check if bRegion's values are the same as aRegion's.
    if (findMatchingValues(bRegion.m_heap, originalArray) == 300){
        return true;
    }
    return false;
}

// Name: copyConstructorEdgeCase
// Description: Tests copy constructor of a heap against itself.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::copyConstructorEdgeCase(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    Region aRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    Crop originalArray[300];
    for (int i = 0; i < 300; i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), moistureGen.getRandNum(), \
        timeGen.getRandNum(), typeGen.getRandNum());
        originalArray[i] = aCrop;
        aRegion.insertCrop(aCrop);
    }
    aRegion = Region(aRegion);
    if (findMatchingValues(aRegion.m_heap, originalArray) == 300){
        return true;
    }
    return false;
}

// Name: assignmentOperatorNormalCase()
// Description: Tests = between two distinct heaps.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::assignmentOperatorNormalCase(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    Crop originalArray[300];
    // Make a different heap equal to a normal heap, then set that equal to a
    // certain value.
    Region aRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    for (int i = 0; i < 300; i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), moistureGen.getRandNum(), \
        timeGen.getRandNum(), typeGen.getRandNum());
        originalArray[i] = aCrop;
        aRegion.insertCrop(aCrop);
    }
    Region bRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    for (int i = 0; i < 300; i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), moistureGen.getRandNum(), \
        timeGen.getRandNum(), typeGen.getRandNum());
        bRegion.insertCrop(aCrop);
    }
    bRegion = aRegion;
    if (findMatchingValues(bRegion.m_heap, originalArray) == 300){
        return true;
    }
    return false;

}

// Name: assignmentOperatorEdgeCase
// Description: Tests = between the same heap.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::assignmentOperatorEdgeCase(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    Region aRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    Crop originalArray[300];
    for (int i = 0; i < 300; i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), moistureGen.getRandNum(), \
        timeGen.getRandNum(), typeGen.getRandNum());
        originalArray[i] = aCrop;
        aRegion.insertCrop(aCrop);
    }
    aRegion = aRegion;
    if (findMatchingValues(aRegion.m_heap, originalArray) == 300){
        return true;
    }
    return false;
}

// Name: findMatchingValues
// Description: Recursive helper function to verify values
// Preconditions: A crop and array exist.
// Postconditions: If the crop is in the array, it is confirmed.
int Tester::findMatchingValues(Crop* root, Crop array[]){
    if (!root){
        return 0;
    }
    // If it finds an exact match from the array, then it returns 1.
    // Althogether, the function should always return 1.
    for (int i = 0; i < 300; i++){
        if ((root->m_cropID == array[i].m_cropID) && \
        (root->m_temperature == array[i].m_temperature) && \
        (root->m_moisture == array[i].m_moisture) && \
        (root->m_time == array[i].m_time) && \
        (root->m_type == array[i].m_type)){
            return (1 + findMatchingValues(root->m_left, array) + \
                    findMatchingValues(root->m_right, array));
        }
    }
    return (findMatchingValues(root->m_left, array) + \
            findMatchingValues(root->m_right, array));
}

// Name: outOfRangeErrorTest
// Description: Tests Out of Range Exception Throwing
// Preconditions: None
// Postconditions: Should return true.
bool Tester::outOfRangeErrorTest(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    Crop newCrop;
    // Catch an error for trying to dequeue an empty queue.
    Region aRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    try {
        newCrop = aRegion.getNextCrop();
    } catch (const std::out_of_range& rangeErr){
        return true;
    }
    // Shouldn't get this far.
    cout << newCrop << endl;
    return false;
}

// Name: domainErrorTest()
// Description: Tests Domain_Error Exception throwing
// Preconditions: None
// Postconditions: Should return True.
bool Tester::domainErrorTest(){
    Random regionGen(10,30);
    Random idGen(MINCROPID,MAXCROPID);
    Random temperatureGen(MINTEMP,MAXTEMP);
    Random moistureGen(MINMOISTURE,MAXMOISTURE);
    Random timeGen(MINTIME,MAXTIME);
    Random typeGen(MINTYPE,MAXTYPE);
    // Catch an error for merging two queues with different priority functions.
    Region aRegion(priorityFn1, MAXHEAP, LEFTIST, regionGen.getRandNum());
    for (int i=0;i<300;i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), moistureGen.getRandNum(), \
        timeGen.getRandNum(), typeGen.getRandNum());
        aRegion.insertCrop(aCrop);
    }
    Region bRegion(priorityFn2, MINHEAP, LEFTIST, regionGen.getRandNum());
    for (int i=0;i<300;i++){
        Crop aCrop(idGen.getRandNum(), temperatureGen.getRandNum(), moistureGen.getRandNum(), \
        timeGen.getRandNum(), typeGen.getRandNum());
        bRegion.insertCrop(aCrop);
    }
    try {
        aRegion.mergeWithQueue(bRegion);
    } catch (const std::domain_error& domainErr){
        return true;
    }
    // Shouldn't get this far.
    return false;
}

// Name: showResult()
// Description: Helps display the results of test cases.
// Preconditions: None
// Postconditions: Results are posted, whether they passed or failed.
void Tester::showResult(string test, bool result){
    if (result){
        cout << test << " Test: Passed." << endl << endl;
    } else {
        cout << test << " Test: Failed." << endl << endl;
    }
}

int main(){
    Tester tester = Tester();
    // minHeap/maxHeap Insertion
    tester.showResult("Min Heap Insertion", \
        tester.minHeapInsertionTest());
    tester.showResult("Max Heap Insertion", \
        tester.maxHeapInsertionTest());
    
    // minHeap/maxHeap Deletion
    tester.showResult("Min Heap Deletion", \
        tester.minHeapDeletionTest());
    tester.showResult("Max Heap Deletion", \
        tester.maxHeapDeletionTest());
    // NPL Property Check
    tester.showResult("Null Path Length (NPL) Property", \
        tester.nplPropertyCheck());
    // Restructuring
    tester.showResult("Priority Restructuring", \
        tester.priorityRestructureTest());
    // MergeQueue Tests
    tester.showResult("Merge Queue Normal", tester.mergeQueueNormalCase());
    tester.showResult("Merge Queue Edge", \
        tester.mergeQueueEdgeCase());

    // Copy Constructor Tests
    tester.showResult("Copy Constructor Normal", \
        tester.copyConstructorNormalCase());
    tester.showResult("Copy Constructor Edge",\
         tester.copyConstructorEdgeCase());
    // Assignment Operator Tests
    tester.showResult("Overloaded Assignment Operator Normal", \
        tester.assignmentOperatorNormalCase());
    tester.showResult("Overloaded Assignment Operator Edge", \
        tester.assignmentOperatorEdgeCase());
    // Out of Range Error Test
    tester.showResult("Out Of Range Error", \
        tester.outOfRangeErrorTest());
    // Domain Error Test
    tester.showResult("Out of Domain Error", \
        tester.domainErrorTest());
    //*/
    return 0;
}

// Priority Functions Given From Driver
int priorityFn1(const Crop &crop) {
    //needs MAXHEAP
    //priority value is determined based on some criteria
    //priority value falls in the range [30-116]
    //the highest priority would be 110+6 = 116
    //the lowest priority would be 30+0 = 30
    //the larger value means the higher priority
    int minValue = 30;
    int maxValue = 116;
    int priority = crop.getTemperature() + crop.getType();
    if (priority >= minValue && priority <= maxValue)
        return priority;
    else
        return 0; // this is an invalid order object
}

int priorityFn2(const Crop &crop) {
    //needs MINHEAP
    //priority value is determined based on some criteria
    //priority value falls in the range [1-103]
    //the highest priority would be 1+0 = 1
    //the lowest priority would be 100+3 = 103
    //the smaller value means the higher priority
    int minValue = 1;
    int maxValue = 103;
    int priority = crop.getMoisture() + crop.getTime();
    if (priority >= minValue && priority <= maxValue)
        return priority;
    else
        return 0; // this is an invalid order object
}
