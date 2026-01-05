/********************************************
 ** File: mytest.cpp
 ** Project: CMSC 341, Project 4 Fall 2025
 ** Author: Gabriel Gyaase
 ** Date: 11/24/2025
 ** Section: 3
 ** Email: ggyaase1@umbc.edu
 **
 ** This file will be where I perform multiple
 ** tests for normal, edge and error cases to
 ** ensure that the Cache class I created 
 ** worked properly.
 ********************************************/
#include "cache.h"
#include <math.h>
#include <algorithm>
#include <random>
#include <vector>
#include <string>
using namespace std;

const int MINSEARCH = 0;
const int MAXSEARCH = 7;
// Sample search strings for testing
const string searchStr[MAXSEARCH+1] = \
{"c++","python","java","scheme","prolog","c#","c","js"};
unsigned int hashCode(const string str);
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
    bool cacheNormalInsertionTest();
    bool cacheCollisionInsertionTest();
    bool findPersonErrorTest();
    bool findPersonNormalTest();
    bool findPersonCollisionTest();
    bool removeNormalTest();
    bool removeCollisionTest();
    bool rehashInsertionTest();
    bool rehashICompletionTest();
    bool rehashRemovalTest();
    bool rehashRCompletionTest();
     // Helps display results.
    void showResult(string test, bool result);
    private:
    bool notInIDList(int num, int arr[]);
};

// Name: cacheNormalInsertionTest
// Description: Checks that Person objects are properly inserted in the cache.
// Preconditions: None
// Postconditions: Should return True
bool Tester::cacheNormalInsertionTest(){
    Random RndID(MINID,MAXID);
    string keyList[50];
    int idList[50];
    bool result = true;
    int placementResult = 0;
    Cache cache(MINPRIME, hashCode, DOUBLEHASH);
    for (int i=0;i<50;i++){
        // generating random data
        string keyVal =  to_string(i); // Unique keys based on index number.
        int idVal = RndID.getRandNum();
        keyList[i] = keyVal;
        idList[i] = idVal;
        Person dataObj = Person(keyVal, idVal, true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    // Checks that the data is inserted in the proper bucket.
    for (int j = 0; j < 50; j++){
        int index = cache.m_hash(keyList[j]) % 101;
        bool placeFound = false;
        for (int i = 0; i < 101; i++){
            if (cache.m_currentTable[index]){
                if ((cache.m_currentTable[index]->m_key == keyList[j]) && \
                (cache.m_currentTable[index]->m_id == idList[j])){
                    if (!placeFound){
                        placementResult++;
                        placeFound = true;
                    }
                }
            }
            if (cache.m_currProbing == QUADRATIC){
                index = cache.quadProbe(keyList[j], i, 101);
            } else if (cache.m_currProbing == LINEAR){
                index = cache.linearProbe(keyList[j], i, 101);
            } else {
                index = cache.doubleHashProbe(keyList[j], i, 101);
            }
        }
    }
    // Last check that the proper amount of cells were created.
    return (result && (placementResult == 50));
}

// Name: cacheCollisionInsertionTest
// Description: Checks that Person objects are properly inserted in the cache,
//              even if they share keys.
// Preconditions: None
// Postconditions: Should return True
bool Tester::cacheCollisionInsertionTest(){
    Random RndID(MINID,MAXID);
    Cache cache(MINPRIME, hashCode, DOUBLEHASH);
    bool result = true;
    Person personList[50];
    int idList[50];
    for (int i = 0; i < 50; i++){
        idList[i] = 0;
    }
    for (int i=0;i<25;i++){
        // generating random data
        string keyVal =  to_string(i); // Unique keys based on index number.
        int idVal = RndID.getRandNum();
        idList[i] = idVal;
        personList[i] = Person(keyVal, idVal, true);
        Person dataObj = Person(keyVal, idVal, true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    for (int i=0; i<25; i++){
        string keyVal =  to_string(i); // Unique keys based on index number.
        int idVal = RndID.getRandNum();
        // Ensures that it's a unique key.
        while (!notInIDList(idVal, idList)){
            idVal = RndID.getRandNum();
        }
        idList[25+i] = idVal;
        personList[25+i] = Person(keyVal, idVal, true);
        Person dataObj = Person(keyVal, idVal, true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    for (int i = 0; i < 50; i++){
        Person thatPerson = \
        cache.getPerson(personList[i].m_key, personList[i].m_id);
        if ((thatPerson.m_key != "") && (thatPerson.m_id != 0)){
            result = (result && true);
        } else {
            result = (result && false);
        }
    }
    return result;
}

// Name: notInIDList
// Description: Checks that an ID hasn't already been used before
// Preconditions: None
// Postconditions: Returns true if unique ID.
bool Tester::notInIDList(int id, int arr[]){
    for (int i = 0; i < 50; i++){
        if (arr[i] == id){
            return false;
        }
    }
    return true;
}

// Name: findPersonErrorTest()
// Description: Attempts to find a person that doesn't exist in the cache
// Preconditions: None
// Postconditions: Should return true.
bool Tester::findPersonErrorTest(){
    Random RndID(MINID,MAXID);
    Random RndStr(MINSEARCH,MAXSEARCH);
    Cache cache(MINPRIME, hashCode, DOUBLEHASH);
    for (int i=0;i<50;i++){
        // generating random data
        Person dataObj = \
        Person(searchStr[RndStr.getRandNum()], RndID.getRandNum(), true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    // HTML isn't a possible key, so it has to return an empty Person.
    Person fakePerson = cache.getPerson("HTML", MINID);
    if ((fakePerson.m_key == "") && (fakePerson.m_id == 0) && \
    (fakePerson.m_used == false)){
        return true;
    }
    return false;
}

// Name: findPersonNormalTest()
// Description: Ensures that the cache can find a person based on key.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::findPersonNormalTest(){
    Random RndID(MINID,MAXID);
    Random RndStr(MINSEARCH,MAXSEARCH);
    Cache cache(MINPRIME, hashCode, DOUBLEHASH);
    int idList[50];
    int theID = 0;
    for (int i=0;i<50;i++){
        // generating random data
        string keyVal =  to_string(i); // Unique keys based on index number.
        int idVal = RndID.getRandNum();
        idList[i] = idVal;
        Person dataObj = Person(keyVal, idVal, true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    theID = idList[49];
    Person thatPerson = cache.getPerson("49", theID);
    if ((thatPerson.m_key == "49") && (thatPerson.m_id == theID)){
        return true;
    }
    return false;
}

// Name: findPersonCollisionTest()
// Description: Ensures the cache can find a person based on key and ID.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::findPersonCollisionTest(){
    Random RndID(MINID,MAXID);
    Random RndStr(MINSEARCH,MAXSEARCH);
    Cache cache(MINPRIME, hashCode, DOUBLEHASH);
    int theID = MINID;
    for (int i=0;i<50;i++){
        // generating random data
        string keyVal = searchStr[RndStr.getRandNum()];
        int idVal = RndID.getRandNum();
        if (keyVal == "c++"){
            theID = idVal;
        }
        Person dataObj = Person(keyVal, idVal, true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    Person thatPerson = cache.getPerson("c++", theID);
    if ((thatPerson.m_key == "c++") && (thatPerson.m_id == theID) && \
    (thatPerson.m_used == true)){
        return true;
    }
    return false;
}

// Name: removeNormalTest()
// Description: Checks that a Person object is soft deleted from the cache.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::removeNormalTest(){
    Random RndID(MINID,MAXID);
    Random RndStr(MINSEARCH,MAXSEARCH);
    Cache cache(MINPRIME, hashCode, DOUBLEHASH);
    int theID = 0;
    int idList[50];
    for (int i=0;i<50;i++){
        // generating random data
        string keyVal =  to_string(i); // Unique keys based on index number.
        int idVal = RndID.getRandNum();
        idList[i] = idVal;
        Person dataObj = Person(keyVal, idVal, true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    theID = idList[49];
    cache.remove(Person("49", theID, true));
    // Removing from the cache means that it is soft deleted, and can't be
    // accessed normally. Therefore, getPerson should return an empty object.
    Person fakePerson = cache.getPerson("49", theID);
    if ((fakePerson.m_key == "") && (fakePerson.m_id == 0)){
        return true;
    }
    return false;
}

// Name: removeCollisionTest()
// Description: Checks that a Person object can be removed based on key and ID.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::removeCollisionTest(){
    Random RndID(MINID,MAXID);
    Random RndStr(MINSEARCH,MAXSEARCH);
    Cache cache(MINPRIME, hashCode, DOUBLEHASH);
    int theID = MINID;
    for (int i=0;i<50;i++){
        // generating random data
        string keyVal = searchStr[RndStr.getRandNum()];
        int idVal = RndID.getRandNum();
        if (keyVal == "c++"){
            theID = idVal;
        }
        Person dataObj = Person(keyVal, idVal, true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    cache.remove(Person("c++", theID, true));
    Person thatPerson = cache.getPerson("c++", theID);
    if ((thatPerson.m_key == "") && (thatPerson.m_id == 0) && \
    (!cache.m_oldTable)){
        return true;
    }
    return false;
}

// Name: rehashInsertionTest()
// Description: Checks that a rehash occurs when too many objects are inserted.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::rehashInsertionTest(){
    Random RndID(MINID,MAXID);
    Person personList[51];
    Cache cache(MINPRIME, hashCode, DOUBLEHASH);
    for (int i = 0; i < 51; i++){ 
        // 51 Insertions will cause the table to start rehashing.
        // generating random data
        string keyVal =  to_string(i); // Unique keys based on index number.
        int idVal = RndID.getRandNum();
        personList[i] = Person(keyVal, idVal, true);
        Person dataObj = Person(keyVal, idVal, true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    // If a rehash was triggered via dinsertion:
    //     1. Old table exists
    //     2. Old cap has the stats of the old Table (Pre-deletion)
    //     3. Rehash has already started.
    if ((cache.m_oldTable) && \
    (cache.m_currentCap > cache.m_oldCap) && (cache.m_oldCap == MINPRIME)){
        return true;
    }
    return false;
}

// Name: rehashICompletionTest()
// Description: Checks that a rehash finishes after insertion.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::rehashICompletionTest(){
    Random RndID(MINID,MAXID);
    // While 51 causes a rehash,
    // 54 is the minimum number you need to complete the rehash.
    // 1 (Initial Rehash) + 1-3 (Additional Rehashes) = Max 4 needed.
    Person personList[54];
    Cache cache(MINPRIME, hashCode, DOUBLEHASH);
    bool result = true;
    for (int i=0;i<54;i++){
        // generating random data
        string keyVal =  to_string(i); // Unique keys based on index number.
        int idVal = RndID.getRandNum();
        personList[i] = Person(keyVal, idVal, true);
        Person dataObj = Person(keyVal, idVal, true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    for (int i = 0; i < 54; i++){
        Person thatPerson = \
        cache.getPerson(personList[i].m_key, personList[i].m_id);
        if ((thatPerson.m_key != "") && (thatPerson.m_id != 0)){
            result = (result && true);
        } else {
            result = (result && false);
        }
    }
    // If the rehash completes, then:
    // 1. m_currCap > 101 (MINPRIME)
    // 2. All values of the old table are in the new table.
    // 3. m_oldTable doesn't exist (anymore).
    return (result && (!cache.m_oldTable) && (cache.m_currentCap > MINPRIME));
}

// Name: rehashRemovalTest()
// Description: Checks that a rehash starts afrer too many objects are deleted.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::rehashRemovalTest(){
    Random RndID(MINID,MAXID);
    Random RndStr(MINSEARCH,MAXSEARCH);
    Person personList[250];
    Cache cache(251, hashCode, DOUBLEHASH); // 251 is a prime number.
    for (int i=0;i<250;i++){
        // generating random data
        // Unique keys based on index number.
        string keyVal = searchStr[RndStr.getRandNum()]; 
        int idVal = RndID.getRandNum();
        personList[i] = Person(keyVal, idVal, true);
        Person dataObj = Person(keyVal, idVal, true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    for (int i = 0; i < 200; i++){
        // Deletes 80% of the tree to trigger a rehash.
        cache.remove(personList[i]);
    }
    // If a rehash was triggered via deletion:
    //     1. Old table exists
    //     2. New cap is smaller than the old one.
    if ((cache.m_oldTable) && (cache.m_currentCap < cache.m_oldCap)){
        return true;
    }
    return false;
}

// Name: rehashRCompletionTest()
// Description: Checks that rehashes finish after completion.
// Preconditions: None
// Postconditions: Should return true
bool Tester::rehashRCompletionTest(){
    Random RndID(MINID,MAXID);
    Random RndStr(MINSEARCH,MAXSEARCH);
    Cache cache(MINPRIME, hashCode, DOUBLEHASH);
    Person personList[250];
    bool result = true;
    for (int i=0;i<250;i++){
        // generating random data
        string keyVal = searchStr[RndStr.getRandNum()];
        int idVal = RndID.getRandNum();
        personList[i] = Person(keyVal, idVal, true);
        Person dataObj = Person(keyVal, idVal, true);
        if (!cache.insert(dataObj)) cout << "Did not insert " << &dataObj << \
        endl;
    }
    for (int i = 0; i < 200; i++){
        // Deletes 80% of the tree to trigger a rehash.
        cache.remove(personList[i]);
    }
    // Removes a nonexistent Person to finish rehashing.
    // Rehashing will still finish, even if it doesn't have anything to remove.
    for (int i = 0; i < 3; i++){
        cache.remove(Person("HTML", MINID, true));
    }
    // Confirms that the remaining people are still in the hash table.
    for (int i = 0; i < 50; i++){
        Person thatPerson = \
        cache.getPerson(personList[200+i].m_key, personList[200+i].m_id);
        if ((thatPerson.m_key != "") && (thatPerson.m_id != 0)){
            result = (result && true);
        } else {
            result = (result && false);
        }
    }
    // If the rehash completes, then:
    // 1. m_currCap < 251 (Current Prime)
    // 2. All values of the old table are in the new table.
    // 3. m_oldTable doesn't exist (anymore).
    return (result && (!cache.m_oldTable) && (cache.m_currentCap < 251));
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
    // Insertion Tests
    tester.showResult("Cache Normal Insertion", \
        tester.cacheNormalInsertionTest());
    tester.showResult("Cache Collision Insertion", \
        tester.cacheCollisionInsertionTest());
    // Find Tests
    tester.showResult("Find Person Error", \
        tester.findPersonErrorTest());
    tester.showResult("Find Person Normal", \
        tester.findPersonNormalTest());
    tester.showResult("Colliding Find Person", \
        tester.findPersonCollisionTest());
    // Removal Tests
    tester.showResult("Removal Normal", \
        tester.removeNormalTest());
    tester.showResult("Collision Removal", \
        tester.removeCollisionTest());
    // Rehashing Tests
    tester.showResult("Rehash Insertion", \
        tester.rehashInsertionTest());
    tester.showResult("Rehash Completion (Insertion)", \
        tester.rehashICompletionTest());
    tester.showResult("Rehash Removal", \
        tester.rehashRemovalTest());
    tester.showResult("Rehash Completion (Removal)", \
        tester.rehashRCompletionTest());
    return 0;
}

unsigned int hashCode(const string str) {
    unsigned int val = 0 ;
    const unsigned int thirtyThree = 33 ;  // magic number from textbook
    for ( int i = 0 ; i < (int)(str.length()); i++)
       val = val * thirtyThree + str[i] ;
    return val ;
 }