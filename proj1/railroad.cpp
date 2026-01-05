//UMBC - CSEE - CMSC 341 - Fall 2025 - Proj1
/********************************************
 ** File: railroad.cpp
 ** Project: CMSC 341, Project 1 Fall 2025
 ** Author: Gabriel Gyaase
 ** Date: 9/18/2025
 ** Section: 3
 ** Email: ggyaase1@umbc.edu
 **
 ** This file contains the Railroad class,
 ** which allows the creation of the doubly
 ** linked list and contributes to manage it.
 ********************************************/
#include "railroad.h"

// Name: Railroad()
// Description: Creates a Railroad object.
// Preconditions: None.
// Postconditions: Creates an empty Railroad object.
Railroad::Railroad(){
  m_numStations = 0;
  m_head = nullptr;
  m_tail = nullptr;
}

// Name: ~Railroad()
// Description: Deallocates a checkers object.
// Preconditions: None.
// Postconditions: Everything is deallocated.
Railroad::~Railroad(){
  clearNetwork();
  m_numStations = 0;
  m_head = nullptr;
  m_tail = nullptr;
}

// Name: ClearNetwork()
// Description: Deallocates the network of railroads.
// Preconditions: The program is ending.
// Postconditions: The network is fully deallocated and
//                 all stations are uninitialized.
void Railroad::clearNetwork(){
  Station* curr = m_head; // Variable that will run through program
  while (m_numStations > 0){
    // Isolates the first node from the linked List.
    curr = m_head;
    m_head = m_head->m_next;
    // Uninitializes all variables
    curr->m_code = 0;
    curr->m_passengers = 0;
    curr->m_next = nullptr;
    curr->m_previous = nullptr;
    curr->m_north = nullptr;
    curr->m_south = nullptr;
    curr->m_east = nullptr;
    curr->m_west = nullptr;
    // Deletes station.
    delete curr;
    m_numStations--;
  }
  m_head = nullptr;
  m_tail = nullptr;
}

// Name: extendAtHead()
// Description: Adds a new node to the start of the linked list.
// Preconditions: None
// Postconditions: A new Station (node) is added and becomes m_head.
bool Railroad::extendAtHead(int newCode, int passengers){
    if (notInList(newCode) and \
	(newCode >= 0) and (passengers >= 0)){
        // Checks if the linked list is empty
        if (empty()){
	    // If there are no Stations, add a Station as m_head and m_tail. 
	    Station* newStation = new Station();
	    newStation->m_code = newCode;
	    newStation->m_passengers = passengers;
	    newStation->m_next = m_head;
	    newStation->m_previous = nullptr;
	    newStation->m_north = nullptr;
	    newStation->m_south = nullptr;
	    newStation->m_east = nullptr;
	    newStation->m_west = nullptr;
	    m_head = newStation;
	    m_tail = newStation;
	    m_numStations++;
	    return true;
	} else {
	    // If there is an m_head or m_tail, add a new one as m_head.
	    Station* newStation = new Station();
	    newStation->m_code = newCode;
	    newStation->m_passengers = passengers;
	    newStation->m_next = m_head;
	    newStation->m_previous = nullptr;
	    newStation->m_north = nullptr;
	    newStation->m_south = nullptr;
	    newStation->m_east = nullptr;
	    newStation->m_west = nullptr;
	    m_head->m_previous = newStation;
	    m_head = newStation;
	    m_numStations++;
	    return true;
	}
    } else {
        return false;
    }
    return false;
}

// Name: extendAtTail()
// Description: Adds a new node to the end of the linked list.
// Preconditions: None
// Postconditions: A new Station (node) is added and becomes m_tail.
bool Railroad::extendAtTail(int newCode, int passengers){
    if (notInList(newCode) and \
	(newCode >= 0) and (passengers >= 0)){
        if (empty()){
	    // If the network is empty, add a node as m_head and m_tail.
	    Station* newStation = new Station();
	    newStation->m_code = newCode;
	    newStation->m_passengers = passengers;
	    newStation->m_next = nullptr;
	    newStation->m_previous = m_tail;
	    newStation->m_north = nullptr;
	    newStation->m_south = nullptr;
	    newStation->m_east = nullptr;
	    newStation->m_west = nullptr;
	    m_head = newStation;
	    m_tail = newStation;
	    m_numStations++;
	    return true;
	} else {
	    // Adds a new Station as m_tail
	    Station* newStation = new Station();
	    Station* currTail = m_tail;
	    newStation->m_code = newCode;
	    newStation->m_passengers = passengers;
	    newStation->m_next = nullptr;
	    newStation->m_previous = m_tail;
	    newStation->m_north = nullptr;
	    newStation->m_south = nullptr;
	    newStation->m_east = nullptr;
	    newStation->m_west = nullptr;
	    currTail->m_next = newStation;
	    m_tail = newStation;
	    m_numStations++;
	    return true;
	}
    } else {
        return false;
    }
}

// Built-In Function
// Name: dump()
// Description: Displays each Station and their directions.
// Preconditions: At least one Station exists.
// Postconditions: Prints the entire network of the railroads.
void Railroad::dump(){
    if (m_head != nullptr){
        int northCode, southCode, eastCode, westCode;
        Station *temp = m_head;
        while(temp != nullptr){
            if (temp->m_north != nullptr) northCode = temp->m_north->m_code;
            else northCode = -1;
            if (temp->m_south != nullptr) southCode = temp->m_south->m_code;
            else southCode = -1;
            if (temp->m_east != nullptr) eastCode = temp->m_east->m_code;
            else eastCode = -1;
            if (temp->m_west != nullptr) westCode = temp->m_west->m_code;
            else westCode = -1;
            cout << temp->m_code << 
                    " (" << 
                    "P: " << temp->m_passengers << 
                    ", N: " << northCode <<
                    ", S: " << southCode <<
                    ", E: " << eastCode <<
                    ", W: " << westCode <<
                    ")" << endl;
            temp = temp->m_next;
        }
    }
}

// Name: makeRoute()
// Description: Creates a route using the directional pointers.
// Preconditions: All the listed nodes exist.
// Postconditions: A new route is fully created. You should be able to travel
//                 with this route with the next function.
bool Railroad::makeRoute(list< pair<int,DIRECTION> > route){
    Station* startStation = nullptr; // The starting station.
    DIRECTION trainDir = NONE; // The direction of the train.
    Station* destStation = nullptr; // The destination station.
    // Step by Step Process
    // 1. If it's the first element, assign it to startStation and move on.
    // 2. It it's not, get the destination element, assign NESW, 
	//    reassign variables and move on.
    // 3. If it's the last element, only assign NESW and return true.
    for (list< pair<int,DIRECTION> >	  \
	   ::iterator it = route.begin(); \
	 it != route.end(); ++it){
        if (it == route.begin()){
	    // If it's the very first node, only get needed info. 
	    startStation = findStation(it->first);
	    trainDir = it->second;
	    if (startStation == nullptr){
	        return false;
	    }
        } else {
	  // If it's not the first node, get the next destStat,
	  // and set their respective directions.
	    destStation = findStation(it->first);
	    if ((startStation == nullptr) or	\
		(destStation == nullptr) or	\
		(startStation == destStation)){
		return false;
	    }
	    // You cannot change any directions that are
	    // already assigned to a station, with the
	    // exception of clearAllRoutes.
	    if (trainDir == NORTH){
	        // NORTH
	        if (startStation->m_north != nullptr){
		    return false;
	        }
	        startStation->setNorth(destStation);
	    } else if (trainDir == EAST){
	        // EAST
	        if (startStation->m_east != nullptr){
	            return false;
	        }
		startStation->setEast(destStation);
	    } else if (trainDir == SOUTH){
	        // SOUTH
	        if (startStation->m_south != nullptr){
		    return false;
		}
		startStation->setSouth(destStation);
	    } else if (trainDir == WEST){
	        // WEST
	        if (startStation->m_west != nullptr){
		    return false;
		}
		startStation->setWest(destStation);
	    } else if (trainDir == NONE){
	        // If the route doesn't point to
	        // any direction, return false.
	        // This doesn't affect the final Station.
	        return false;
	    }
	    // Resets variables for the next iteration.
	    startStation = destStation;
	    trainDir = it->second;
	}
    }
    // If it hasn't returned false yet, return true.
    return true;
}

// Name: travel()
// Description: Travels a route using the directional pointers.
// Preconditions: All the listed Station exist and have their
//                respective directions as the next Station.
// Postconditions: The final destination station is updated
//                 with the sum passengers. The stations it
//                 traveled through should have 0 passengers.
int Railroad::travel(list< pair<int,DIRECTION> > route){
    // This one's essentially the same as makeRoute.
    int passTotal = 0; // The number of passengers increased.
    DIRECTION trainDir = NONE; // The direction the train is going.
    Station* startStation = nullptr; // The starting station.
    Station* destStation = nullptr; // The next station.
    for (list< pair<int,DIRECTION> > ::iterator it = route.begin(); \
	it != route.end(); ++it){
        if (it == route.begin()){
	    // If it's the first station, assign variables, add passengers, 
		// then move on.
	    startStation = findStation(it->first); 
	    trainDir = it->second;
	    passTotal += startStation->m_passengers;
	    if (startStation == nullptr){
	        return -1;
	    }
	} else {
	    // Else, move passengers to correct spot.
	    destStation = findStation(it->first);
	    // Cannot go towards a nullptr.
	    if ((startStation == nullptr) or \
		(destStation == nullptr) or
		(startStation == destStation)){
	        return -1;
	    }
	    // Checks that there is a route between the stations.
	    if (trainDir == NORTH){
	        // NORTH
	        if (destStation != startStation->m_north){
	          return -1;
		}
	    } else if (trainDir == EAST){
	        // EAST
	        if (destStation != startStation->m_east){
		    return -1;
		}
	    } else if (trainDir == SOUTH){
	        // SOUTH
	        if (destStation != startStation->m_south){
		    return -1;
		}
	    } else if (trainDir == WEST){
	        // WEST 
	        if (destStation != startStation->m_west){
		    return -1;
		}
	    } else {
	        // NONE
	        return -1;
	    }
	    // Reassigns variables for next iteration
	    startStation = findStation(it->first);
	    trainDir = it->second;
	    // Increments passengers.
	    passTotal += startStation->m_passengers;
	}
    }
    // Returns passTotal when finished.
    return passTotal;
}

// Name: setNumPassengers()
// Description: Changes the number of passengers at a station.
// Preconditions: The mentioned node exists.
// Postconditions: That station gains a new number of passengers.
bool Railroad::setNumPassengers(int code, int passengers){
  Station* curr = m_head; // Head of the linked list.
    // Circles through Linked List for a matching station. 
    while (curr != nullptr){
        if (curr->m_code == code){
	    // If the Station is found, updates m_passengers. 
            curr->m_passengers = passengers;
            return true;
        }
	curr = curr->m_next;
    }
    // If the Station can't be found, return false.
    return false;
}

// Name: removeStation()
// Description: Deletes a selected Station from the network.
// Preconditions: A Station with the given code exists.
// Postconditions: That station is deleted, and nothing points to it.
bool Railroad::removeStation(int aCode){
    Station* curr = m_head; // Holds the soon to be deleted data.
    Station* target = findStation(aCode); // The station to be deleted.
    if (empty()) {
        // Cannot remove a Station from an empty list.
        return false;
    } else {
        if (findStation(aCode) != nullptr){
            while (curr != nullptr){
	        // Removes all occurrences of  
	        if (curr->m_north == target){
	            curr->m_north = nullptr;
		}
		if (curr->m_east == target){
	            curr->m_east = nullptr;
		}
		if (curr->m_south == target){
	            curr->m_south = nullptr;
		}
		if (curr->m_west == target){
	            curr->m_west = nullptr;
		}
		curr = curr->m_next;
	    }
	    curr = m_head;
	    // Finds the Station to delete and deallocte it.
	    while (curr != nullptr) {
	        if (curr->m_code == aCode) {
		    // Assigns surrounding variables to each other.
		    Station* prev = curr->m_previous;
		    Station* next = curr->m_next;
		    if (prev != nullptr){
		        prev->m_next = next;
		    }
		    if (next != nullptr){
		        next->m_previous = prev;
		    }
		    // Assigns m_head and m_tail if needed.
		    if (curr == m_head) {
		        m_head = next;
		    }
		    if (m_tail == curr){
		        m_tail = prev;
		    }
		    m_numStations--;
		    // Clear the node's information.
		    curr->m_code = -1;
		    curr->m_passengers = 0;
		    curr->m_next = nullptr;
		    curr->m_previous = nullptr;
		    curr->m_north = nullptr;
		    curr->m_south = nullptr;
		    curr->m_east = nullptr;
		    curr->m_west = nullptr;
		    delete curr;
		    return true;
		}
		curr = curr->m_next;
	    }
	}
    }
    return false;
}
// Name: clearAllRoutes()
// Description: Removes all directional pointers from the network.
// Preconditions: At least one node exists.
// Postconditions: No stations point towards each other anymore.
void Railroad::clearAllRoutes(){
    if (!empty()){
        Station* curr = m_head;
	// Iterates through all of the Stations and removes the NESW.
	while (curr != nullptr){
	    curr->m_north = nullptr;
	    curr->m_east = nullptr;
	    curr->m_south = nullptr;
	    curr->m_west = nullptr;
	    curr = curr->m_next;
	}
    }
}

// Name: operator=
// Description: Overloaded Assignment Operator
// Preconditions: A distinct railroad object is given.
// Postconditions: The original object copies the inserted one.
const Railroad & Railroad::operator=(const Railroad & rhs){
    int statCount = 0; // Holds the size of the new linked list
    Station* curr = nullptr; // The current Station
    if (this != &rhs){
        if (!empty()){
	    // Deallocates all memory from original linked list. 
	    clearNetwork();
	}
	// Checks for the size of the linked list.
	curr = rhs.m_head;
	while (curr != nullptr){
	    statCount++;
	    curr = curr->m_next;
	}
	int statCodes[statCount]; // List of the Station codes
	int statPassengers[statCount]; // List of the passenger numbers
	// Find something to copy over the m_next and m_previous pointers.
	// Station* prevStats[statCount];
	// m_next takes care of itself.
	// Idea 1: List of Pairs
	Station* nRoutes[statCount]; // North addresses
	Station* eRoutes[statCount]; // East addresses
	Station* sRoutes[statCount]; // South addresses
	Station* wRoutes[statCount]; // West addresses
	curr = rhs.m_head;
	int currStat = 0; // The index of the current station
	while (curr != nullptr){
	    // Copies data from rhs.
	    statCodes[currStat] = curr->m_code;
	    statPassengers[currStat] = curr->m_passengers;
	    nRoutes[currStat] = curr->m_north;
	    eRoutes[currStat] = curr->m_east;
	    sRoutes[currStat] = curr->m_south;
	    wRoutes[currStat] = curr->m_west;
	    currStat++;
	    curr = curr->m_next;
	}
	// Creates new stations.
	// No need to reverse the list, as it's inserted at tail.
	for (int i = 0; i < statCount; i++) {
	  extendAtTail(statCodes[i], statPassengers[i]);
	}
	curr = this->m_head;
	currStat = 0;
	while (curr != nullptr){
	    // Check if the other code works for previous and next
	    curr->setNorth(nRoutes[currStat]);
	    curr->setEast(eRoutes[currStat]);
	    curr->setSouth(sRoutes[currStat]);
	    curr->setWest(wRoutes[currStat]);
	    currStat++;
	    curr = curr->m_next;
	}
    }
    return *this;
}

// Name: Railroad()
// Description: Copy Constructor
// Preconditions: A distinct station is given.
// Postconditions: A new railroad network is created.
Railroad::Railroad(const Railroad & rhs){
    m_head = nullptr;
    m_tail = nullptr;
    m_numStations = 0;
    int statCount = 0; // Holds the size of the new linked list
    Station* curr = nullptr; // Iterator of linked lists.
    // Checks for the size of the linked list.
    curr = rhs.m_head;
    while (curr != nullptr){
        statCount++;
	curr = curr->m_next;
    }
    int statCodes[statCount]; // List of the Station codes
    int statPassengers[statCount]; // List of the passenger numbers
    // Find something to copy over the m_next and m_previous pointers.
    Station* nRoutes[statCount]; // North addresses
    Station* eRoutes[statCount]; // East addresses
    Station* sRoutes[statCount]; // South addresses
    Station* wRoutes[statCount]; // West addresses
    curr = rhs.m_head;
    int currStat = 0; // The index of the current station
    while (curr != nullptr){
	// Copies info from rhs
	statCodes[currStat] = curr->m_code;
	statPassengers[currStat] = curr->m_passengers;
	nRoutes[currStat] = curr->m_north;
	eRoutes[currStat] = curr->m_east;
	sRoutes[currStat] = curr->m_south;
	wRoutes[currStat] = curr->m_west;
	currStat++;
	curr = curr->m_next;
    }
    // Inserts new Stations at tail
    for (int i = 0; i < statCount; i++) {
        extendAtTail(statCodes[i], statPassengers[i]);
    }
    curr = this->m_head;
    currStat = 0;
    while (curr != nullptr){
        // Sets all NESW to the new Stations.
	curr->setNorth(nRoutes[currStat]);
	curr->setEast(eRoutes[currStat]);
	curr->setSouth(sRoutes[currStat]);
	curr->setWest(wRoutes[currStat]);
	currStat++;
	curr = curr->m_next;
    }
}
