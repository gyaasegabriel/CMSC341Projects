#include "railroad.h"
/********************************************
 ** File: mytest.cpp
 ** Project: CMSC 341, Project 1 Fall 2025
 ** Author: Gabriel Gyaase
 ** Date: 9/22/2025
 ** Section: 3
 ** Email: ggyaase1@umbc.edu
 **
 ** This file will be where I perform multiple
 ** tests for normal, edge and error cases to
 ** ensure that the railroad doubly linked list
 ** I created works properly.
 ********************************************/

class Tester{
public:
  // Test function declarations
  bool createNetwork(int size); // Normal Creation
  bool copyNetwork(Railroad network); // Overloaded Operator
  bool createNetworkCopy(Railroad network); // Copy Constructor
  bool readForward(Railroad network); // m_next
  bool readBackward(Railroad network); // m_previous
  bool verifySize(Railroad network); // Confirms size of a Railroad.
  bool InsertAtHeadTest(int code, int pass, bool empty); // insert at head
  bool InsertAtTailTest(int code, int pass, bool empty); // insert at tail
  bool deleteStation(Railroad &network, int code); // Removes a station
  bool createRoute(Railroad& network, list< pair<int,DIRECTION> > route); 
  // Create and attempted overwriting of a route
  bool travelRoute(Railroad& network, list< pair<int,DIRECTION> > route); 
  // Travels (accepted and attempted)
  void showResult(string test, bool intendedResult, bool actualResult); 
  // Outputs the result for simplicity.
  void fillList(list< pair<int,DIRECTION> >& route, int change); 
  // Fills list for routes.
  void clearRoutes(Railroad& network); // Clears routes from a network.
private:
};

// Name: createNetwork()
// Description: Creates a Railroad object.
// Preconditions: None.
// Postconditions: Creates a Railroad object of a specified size.
bool Tester::createNetwork(int size){
  Railroad network = Railroad(); // Creates a railroad object.
    if (size == 0){
      if ((network.m_head == nullptr) and	\
	  (network.m_tail == nullptr) and\
	  (network.m_numStations == 0)){
	  return true;
      } else {
	  return false;
      }
    } else {
        for (int i = 0; i < size; i++){
            network.extendAtTail(i, i + 1);
	}
	if ((network.m_numStations != size) or	\
	    (network.m_head->m_code != 0) or	\
	    (network.m_tail->m_code != size-1)){
	    return false;
	} else {
	    return true;
	}
    }
    return false;
}

// Name: copyNetwork()
// Description: Creates a Railroad object.
// Preconditions: The original network exists.
// Postconditions: Copies everything using an overloaded assignment operator.
bool Tester::copyNetwork(Railroad network){
    // Intended to use the overloaded assignment operator.
    Railroad copy = Railroad();
    copy = network;
    Station* curr1 = network.m_head;
    Station* curr2 = copy.m_head;
    // Checks Railroad information for incorrect info.
    // Pointers cannot be compared, as they must
    //     hold different addresses.
    if ((copy.m_head->m_code != network.m_head->m_code) and \
	(copy.m_tail->m_code != network.m_tail->m_code) and \
	(copy.m_numStations != network.m_numStations)){
        return false;
    }
    while ((curr1 != nullptr) and (curr2 != nullptr)){
        if ((curr1->m_code != curr2->m_code) or			\
	    (curr1->m_passengers != curr2->m_passengers)){
	    return false;
	}
	curr1 = curr1->m_next;
	curr2 = curr2->m_next;
    }
    return true;
}

// Name: createNetworkcopy()
// Description: Creates a Railroad object.
// Preconditions: A network exists.
// Postconditions: Creates an Railroad object using the copy constructor.
bool Tester::createNetworkCopy(Railroad network){
    // Intended to use the copy constructor.
    Railroad copy = Railroad(network);
    Station* curr1 = network.m_head;
    Station* curr2 = copy.m_head;
    // Checks Railroad information for incorrect info.
    // Pointers cannot be compared, as they must
    //     hold different addresses.
    if ((copy.m_head->m_code != network.m_head->m_code) and \
	(copy.m_tail->m_code != network.m_tail->m_code) and \
	(copy.m_numStations != network.m_numStations)){
      // If anything is incorrect, return false;
      return false;
    }
    while ((curr1 != nullptr) and (curr2 != nullptr)){
      if ((curr1->m_code != curr2->m_code) or                 \
	  (curr1->m_passengers != curr2->m_passengers)){
	// If anything doesn't match, return false.
	return false;
      }
      curr1 = curr1->m_next;
      curr2 = curr2->m_next;
    }
    return true;
}

// Name: readForward()
// Description: Iterates through Railroad object.
// Preconditions: None.
// Postconditions: Tests that all nodes are connected.
//                 through m_next.
bool Tester::readForward(Railroad network){
    Station* curr = network.m_head;
    int totalPassengers = 0;
    while (curr != nullptr){
	totalPassengers += curr->getNumPassengers();
	curr = curr->getNext();
    }
    // Uses passengers as a way to ensure nodes hold
    // the correct data. If a node is missing, then
    // it will return false.
    if (totalPassengers == (network.m_numStations * 10)){
        return true;
    }
    return false;
}

// Name: readBackward()
// Description: Iterates through Railroad object.
// Preconditions: None.
// Postconditions: Tests that all Stations are connected
//                 through m_previous.
bool Tester::readBackward(Railroad network){
     Station* curr = network.m_tail;
     int totalPassengers = 0;
     while (curr != nullptr){
	 totalPassengers += curr->getNumPassengers();
	 curr = curr->getPrevious();
     }
     if (totalPassengers == (network.m_numStations * 10)){
         return true;
     }
     return false;
}

// Name: verifySize()
// Description: Checks the size of a Railroad.
// Preconditions: None.
// Postconditions: Tests that there is a correct size of Stations.
bool Tester::verifySize(Railroad network){
    Station* curr = network.m_head;
    int statSize = 0;
    while (curr != nullptr){
        statSize++;
        curr = curr->getNext();
    }
    if (statSize == network.m_numStations){
      return true;
    }
    return false;
}

// Name: InsertAtHeadTest()
// Description: Adds a new station at m_head.
// Preconditions: None.
// Postconditions: Tests that new Stations are inserted properly.
bool Tester::InsertAtHeadTest(int code, int pass, bool empty){
    Railroad test = Railroad();
    int testCode = 0;
    if (empty == true){
        test.extendAtHead(code, 1);
    } else {
      for (int i = 0; i < 300; i++){
	  test.extendAtTail(i, 1);
      }
      test.extendAtHead(code, pass);
    }
    testCode = test.m_head->getStationCode();
    if (testCode == code){
        return true;
    }
    return false;
}

// Name: InsertAtTailTest()
// Description: Adds a new station at m_tail.
// Preconditions: None.
// Postconditions: Tests that new Stations are inserted properly.
bool Tester::InsertAtTailTest(int code, int pass, bool empty){
    Railroad test = Railroad();
    int testCode = 0;
    if (empty == true){
        test.extendAtTail(code, 1);
    } else {
        for (int i = 0; i < 300; i++){
	    test.extendAtHead(i, 1);
	}
	test.extendAtTail(code, pass);
    }
    testCode = test.m_tail->getStationCode();
    if (testCode == code){
        return true;
    } else {
        return false;
    }
}

// Name: deleteStation()
// Description: Removes a station from a Railroad.
// Preconditions: A Railroad has more than one Station.
// Postconditions: Tests that deleted Stations are properly removed from the network.
bool Tester::deleteStation(Railroad &network, int code){
    network.removeStation(code);
    if (network.notInList(code)){
        return true;
    } else {
        return false;
    }
}

// Name: createRoute()
// Description: Assigns new routes to a Railroad.
// Preconditions: A Railroad has more than one Station.
// Postconditions: Tests that routes are properly created.
bool Tester::createRoute(Railroad &network, list< pair<int,DIRECTION> > route){
    network.makeRoute(route);
    Station* startStation = nullptr; // The starting station
    DIRECTION trainDir = NONE; // Direction of the next station
    Station* destStation = nullptr; // The destination station
    for (list< pair<int,DIRECTION> > ::iterator it = route.begin(); \
    it != route.end(); ++it){
      if (it == route.begin()){
	startStation = network.findStation(it->first);
	trainDir = it->second;
      } else {
	destStation = network.findStation(it->first);
	// Cannot go towards a nullptr.
	if ((startStation == nullptr) or \
	    (destStation == nullptr) or
	    (startStation == destStation)){
	    return false;
	}
	// Checks that there is a route between the stations.
	if (trainDir == NORTH){
	  // NORTH
	  if (destStation != startStation->m_north){
	      return false;
	  }
	} else if (trainDir == EAST){
	  // EAST
	  if (destStation != startStation->m_east){
	      return false;
	  }
	} else if (trainDir == SOUTH){
	  // SOUTH
	  if (destStation != startStation->m_south){
	      return false;
	  }
	} else if (trainDir == WEST){
	  // WEST
	  if (destStation != startStation->m_west){
	      return false;
	  }
	} else {
	  // NONE
	    return false;
	}
	// Reassigns variables for next iteration
	startStation = destStation;
	trainDir = it->second;
      }
    }
    return true;
}

// Name: travelRoute()
// Description: Confirms that traveling went through.
// Preconditions: A railroad has more than one station,
//                and a route is already created with
//                makeRoute.
// Postconditions: Tests that it's possible to travel
//                 between different Stations.
bool Tester::travelRoute(Railroad &network, list< pair<int,DIRECTION> > route){
    int passengers = network.travel(route);
    // Route should already be verified.
    if (passengers > -1){
        return true;
    } else {
        return false;
    }
}

// Name: showResult()
// Description: Reports the result of a test.
// Preconditions: A test is performed.
// Postconditions: Confirms if the test was a success or failure.
void Tester::showResult(string test, bool intendedResult, bool actualResult){
    if (intendedResult == actualResult){
        cout << endl << "\t" << test << " Test: PASSED" << endl << endl;
    } else {
        cout << endl << "\t" << test << " Test: FAILED" << endl << endl;
    }
}

// Name: fillList()
// Description: Creates lists for routing.
// Preconditions: None.
// Postconditions: Different routes are made to test
//                 makeRoute and travelRoute.
void Tester::fillList(list< pair<int,DIRECTION> > &route, int change){
    if (change == 1){
        // Two lists going in the same direction
        route.push_back(pair<int,DIRECTION>(49,NORTH));
	route.push_back(pair<int,DIRECTION>(52,SOUTH));
	route.push_back(pair<int,DIRECTION>(87,EAST));
	route.push_back(pair<int,DIRECTION>(163,WEST));
	route.push_back(pair<int,DIRECTION>(87,EAST));
	route.push_back(pair<int,DIRECTION>(200,NONE));
    } else if (change == 2){
        // One element points to NONE
        route.push_back(pair<int,DIRECTION>(49,NORTH));
	route.push_back(pair<int,DIRECTION>(52,SOUTH));
	route.push_back(pair<int,DIRECTION>(87,NONE));
	route.push_back(pair<int,DIRECTION>(163,WEST));
	route.push_back(pair<int,DIRECTION>(200,NONE));
    } else if (change == 3){
        // One element doesn't exist.
        route.push_back(pair<int,DIRECTION>(49,NORTH));
	route.push_back(pair<int,DIRECTION>(52,SOUTH));
	route.push_back(pair<int,DIRECTION>(987,EAST));
	route.push_back(pair<int,DIRECTION>(163,WEST));
	route.push_back(pair<int,DIRECTION>(200,NONE));
    } else {
      // Normal route creation
      route.push_back(pair<int,DIRECTION>(49,NORTH));
      route.push_back(pair<int,DIRECTION>(52,SOUTH));
      route.push_back(pair<int,DIRECTION>(87,EAST));
      route.push_back(pair<int,DIRECTION>(163,WEST));
      route.push_back(pair<int,DIRECTION>(200,NONE));
    }
}
// Name: clearRoutes()
// Description: Removes all directions from a Railroad.
// Preconditions: None.
// Postconditions: No node should point to any direction.
void Tester::clearRoutes(Railroad &network){
    network.clearAllRoutes();
}

int main(){
    Tester tester = Tester(); // The tester that will perform the tests.
    Railroad network1; // Will serve as the completed railroad.
                       // Used for route making and travel.
    Railroad network2; // Will serve as the empty Railroad.
    Railroad network3; // Will serve as a copied railroad for deletion.
    // Fills network1 and network3.
    for (int i = 0; i < 300; i++){
        network1.extendAtTail(i, DEFNUMPASS);
    }
    network3 = network1;
    // Test Group 1: Linked List Creation
    //    1: Creating a normal network
    tester.showResult("Normal Railroad Creation Normal Case", \
        true, tester.createNetwork(300));
    //    2: Creating an empty network
    tester.showResult("Empty Railroad Creation Edge Case", \
        true, tester.createNetwork(0));
    //    2: Copy Constructor
    tester.showResult("Copy Constructor Normal Case", true, \
        tester.createNetworkCopy(network1));
    //    3: Overloaded Assignment Operator
    tester.showResult("Overloaded Assignment Operator Normal Case", \
        true, tester.copyNetwork(network1));

    // Test Group 2: Network Traversal
    //    4: Moving forwards through m_next
    tester.showResult("Forwards Traversal Normal Case", true, \
        tester.readForward(network1));
    //    5: Moving backwards through m_previous
    tester.showResult("Backwards Traversal Normal Case", true, \
        tester.readBackward(network1));


    // Test Group 3: Network Size
    //    6: Checking the size of an initialized list.
    tester.showResult("Railroad Size Normal Case", true, \
        tester.verifySize(network1));
    //    7: Checking the size of an empty list.
    tester.showResult("Empty Railroad Size Edge Case", true, \
        tester.verifySize(network2));

    
    // Test Group 4: Insertion
    //    8: Inserting at head (normal)
    tester.showResult("Railroad Head Insertion Normal Case", true, \
        tester.InsertAtHeadTest(300, 1, false));
    //    9: Inserting at head (empty list)
    tester.showResult("Empty Railroad Head Insertion Edge Case", true, \
        tester.InsertAtHeadTest(300, 1, true));
    //    10: Inserting a pre-exisiting Station from head.
    tester.showResult("Exisitng Station Head Insertion Error Case", false, \
        tester.InsertAtHeadTest(1, 1, false));
    //    11: Inserting a Station with a negative code.
    tester.showResult("Invalid Code Station Head Insertion Erorr Case", false,\
        tester.InsertAtHeadTest(-1, 1, false));
    //    12: Inserting a Station with negative passengers.
    tester.showResult("Negative Passengers Station Head Insertion Error Case",\
         false, tester.InsertAtHeadTest(300, -1, false));
    //    13: Inserting at tail (normal)
    tester.showResult("Normal Railroad Tail Insertion Normal Case", true,\
        tester.InsertAtTailTest(300, 1, false));
    //    14: Inserting at tail (empty list)
    tester.showResult("Empty Railroad Tail Insertion Edge Case", true,\
        tester.InsertAtTailTest(300, 1, true));
    //    15: Inserting a pre-existing Station from tail.
    tester.showResult("Exisitng Station Tail Insertion Error Case", false,\
        tester.InsertAtTailTest(1, 1, false));
    //    16: Inserting a Station with a negative code.
    tester.showResult("Invalid Code Station Tail Insertion Error Case", false,\
        tester.InsertAtTailTest(-1, 1, false));
    //    17: Inserting a Station with negative passengers.
    tester.showResult("Negative Passengers Station Tail Insertion Error Case",\
        false, tester.InsertAtTailTest(300, -1, false));
    
    // Test Group 5: Deletion
    //    18: Deleting a random Station
    tester.showResult("Arbitrary Station Removal Normal Case", true,\
        tester.deleteStation(network3, 150));
    //    19: Deleting station at m_head
    tester.showResult("Head Station Removal Edge Case", true,\
        tester.deleteStation(network3, 0));
    //    20: Deleting station at m_tail
    tester.showResult("Tail Station Removal Edge Case", true,\
        tester.deleteStation(network3, 299));
    //    21: Deleting from an empty Railroad.
    // If the node cannot be removed, then it would automatically return true.
    tester.showResult("Empty Railroad Station Removal Error Case", true,\
        tester.deleteStation(network2, 1));
    //    22: Deleting a station that doesn't exist
    // Same logic as 21.
    tester.showResult("Nonexistent Station Removal Error Case", true,\
        tester.deleteStation(network3, 300));

    // Test Group 6: Routing
    list<pair<int,DIRECTION>> route1; // Planned route for travel.
    tester.fillList(route1, 0);
    list<pair<int,DIRECTION>> route2; // Incorrect Travel Route
    tester.fillList(route2, 1); // Attempts to overwrite direction
    list<pair<int,DIRECTION>> route3; // Incorrect Travel Route
    tester.fillList(route3, 2); // Has the station that points to NONE
    list<pair<int,DIRECTION>> route4;
    tester.fillList(route4, 3); // Has a station that doesn't exist.
    list<pair<int,DIRECTION>> route5;
    //    23: Normal Routing
    tester.showResult("Route Creation Normal Case", true,		\
		      tester.createRoute(network1, route1));
    //    24: Have a Station in between two stations in the same direction.
    //        (2 is south of 5, which is also north of 8)
    //        (5's south would be 8 and not 2)
    tester.showResult("Overwritten Route Creation Error Case", false,	\
		      tester.createRoute(network1, route2));
    //    25: Have A Station point to NONE Direction
    tester.showResult("Broken Route Creation Error Case", false,		\
		      tester.createRoute(network1, route3));
    //    26: Have a station that doesn't exist.
    tester.showResult("Nonexistent Station Route Creation Error Case", false,\
		      tester.createRoute(network1, route4));
    //    27: Creating a route without any Stations.
    tester.showResult("Stationless Route Creation Edge Case", true,	\
		      tester.createRoute(network1, route5));


    // Test Group 7: Traveling
    //    28: Traveling normally.
    // Resets routes for proper travel.
    tester.clearRoutes(network1);
    tester.createRoute(network1, route1);
    tester.showResult("Route Travel Normal Case", true,		\
		      tester.travelRoute(network1, route1));
    //    29: Having a station that gets overwritten.
    tester.showResult("Overwritten Route Travel Error Case", false,	\
		      tester.travelRoute(network1, route2));
    //    30: Traveling to a node that doesn't exist.
    tester.showResult("Nonexistent Station Route Travel Error Case", false,	\
		      tester.travelRoute(network1, route4));
    //    31: One direction states NONE
    tester.showResult("Broken Route Travel Error Case", false,		\
		      tester.travelRoute(network1, route3));
    //    32: Creating a route without any Stations
    tester.showResult("Stationless Route Travel Edge Case", true,		\
		      tester.travelRoute(network1, route5));
    //    33: Attempting to travel after clearAllRoutes.
    tester.clearRoutes(network1);
    tester.showResult("Erased Route Creation Error", false,\
		      tester.travelRoute(network1, route1));
    return 0;
}
