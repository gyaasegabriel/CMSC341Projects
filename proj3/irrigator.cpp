// CMSC 341 - Fall 2025 - Project 3
#include "irrigator.h"
/********************************************
 ** File: irrigator.cpp
 ** Project: CMSC 341, Project 3 Fall 2025
 ** Author: Gabriel Gyaase
 ** Date: 10/30/2025
 ** Section: 3
 ** Email: ggyaase1@umbc.edu
 **
 ** Creates the Region and Irrigator
 ** objects, and the functions in order to
 ** manage each of those objects.
 *******************************************/

// Name: Region()
// Description: Regions are Leftist/Skew Heaps of Crops
// Preconditions: None
// Postconditions: An empty Region is created.
Region::Region(){ 
  m_heap = nullptr;
  m_size = 0;
  // m_priorFunc = priorityFn1; // Default priority for now
  m_heapType = NOTYPE;
  m_structure = NOSTRUCT;
  m_regPrior = 1; // Not sure what the "default value" here is. Come back to this. 
}

// Name: Region()
// Description: Regions are Leftist/Skew Heaps of Crops
// Preconditions: None
// Postconditions: A region with the provided legal information is created.
Region::Region(prifn_t priFn, HEAPTYPE heapType, STRUCTURE structure, int regPrior)
{
  if ((structure == NOSTRUCT) || (heapType == NOTYPE) || (priFn == nullptr)){
      // Creates an empty object if invalid parameters.
      m_heap = nullptr;
      m_size = 0;
      m_priorFunc = nullptr;
      m_heapType = NOTYPE;
      m_structure = NOSTRUCT;
      m_regPrior = 0;
  } else {
      // If all parameters are valid, constructs a copied object.
      m_heap = nullptr;
      m_size = 0;
      m_priorFunc = priFn;
      m_heapType = heapType;
      m_structure = structure;
      m_regPrior = regPrior;
  }
}

// Name: ~Region()
// Description: Deallocates the Crop within the Region object.
// Preconditions: None
// Postconditions: The region is deallocated and its values are 
//                 set to their default values.
Region::~Region() 
{
  clear();
}

// Name:clear()
// Description: Deletes all crops
// Preconditions: A region exists.
// Postconditions: Deallocates each root.
void Region::clear() {
  m_priorFunc = nullptr;
  m_heapType = NOTYPE;
  m_structure = NOSTRUCT;
  m_size = 0;
  m_regPrior = 0;
  if (m_heap){
    deleteAllCrops(m_heap);
  }
  m_heap = nullptr;
}

// Name: deleteAllCrops()
// Description: Deletes all crops by deallocating them
// Preconditions: A region exists.
// Postconditions: Deallocates each root recursively.
void Region::deleteAllCrops(Crop*& root){
  if (!root){
    return;
  } else {
      // Deletes all left nodes of root
      deleteAllCrops(root->m_left);
      root->m_left = nullptr;
      // Deletes all right nodes of root.
      deleteAllCrops(root->m_right); 
      root->m_right = nullptr;
      delete root;
      root = nullptr;
  }
}

// Name: Region() copy constructor
// Description: Copies a Region given a similar one.
// Preconditions: A region exists
// Postconditions: A new identical region is created using the original's 
//                 information.
Region::Region(const Region& rhs) {
  // Initializes original variables
  m_priorFunc = rhs.getPriorityFn();
  m_heapType = rhs.getHeapType();
  m_structure = rhs.getStructure();
  m_regPrior = rhs.m_regPrior;
  m_size = rhs.m_size;
  m_heap = nullptr;
  insertAllCrops(m_heap, rhs.m_heap);
}

// Name: operator=
// Description: Sets one region equal to another.
// Preconditions: Two regions exist.
// Postconditions: One is changed so that it has the other's values.
Region& Region::operator=(const Region& rhs) {
  // Virtually the same as the copy constructor
  if (this != &rhs){
    if (m_heap){
      deleteAllCrops(m_heap); // Deletes all current crops in m_heap.
    }
    if (rhs.m_heap){
      insertAllCrops(m_heap, rhs.m_heap); // Inserts all of rhs' Crops in m_heap.
    }
    m_priorFunc = rhs.m_priorFunc;
    m_heapType = rhs.m_heapType;
    m_structure = rhs.m_structure;
    m_regPrior = rhs.m_regPrior;
    m_size = rhs.m_size;
  }
  return *this;
}


// Name:insertAllCrops()
// Description: Adds all crops to a given root.
// Preconditions: The crop given is not nullptr.
// Postconditions: That crops and its children are added to the root.
void Region::insertAllCrops(Crop* &curr, Crop* rhsRoot){
    // pre-order traversal
    if (rhsRoot){
      curr = new Crop(rhsRoot->m_cropID, rhsRoot->m_temperature, 
      rhsRoot->m_moisture, rhsRoot->m_time, rhsRoot->m_type);
      curr->m_npl = rhsRoot->m_npl;
      insertAllCrops(curr->m_left, rhsRoot->m_left);
      insertAllCrops(curr->m_right, rhsRoot->m_right);
    } else {
      return;
    }
    /*
    curr root and rhs root. Then set the curr crop to rhs crop with the new Data.
    With overloaded constructor.
    */
}

// Name: mergeWithQueue()
// Description: Merges two different heaps
// Preconditions: Two regions exist.
// Postconditions: One region's values is added the other, and is deleted.
void Region::mergeWithQueue(Region& rhs) {
  // Merge queues from rhs to this one.
  // Throw a domain_error exception if the
  //     the priority functions, or data
  //     structures are different.
  // You also cannot merge a heap with itself.
  if (this != &rhs){
      if ((m_priorFunc != rhs.m_priorFunc) || \
          (m_structure != rhs.m_structure)){
          throw domain_error("Heap types don't match.");
      }
      // Insert all of the values from rhs, then delete them.
      m_heap = mergeHeaps(m_heap, rhs.m_heap);
      m_size += rhs.m_size;
      if (rhs.m_heap){
          rhs.clear();
          rhs.m_heap = nullptr;
      }
  }
}



// Name:insertCrop()
// Description: Inserts a Crop
// Preconditions: A crop object exists
// Postconditions: That crop is added to the Region heap.
bool Region::insertCrop(const Crop& crop) {
  if ((m_structure == NOSTRUCT) || (m_heapType == NOTYPE) \
  || (m_priorFunc == nullptr)){
    // Rejects crop if it has illegal values.
    return false;
  }
  if (m_priorFunc(crop) <= 0){
    return false;
  } else {
    // cout << "Creating new Crop object" << endl;
    Crop* newCrop = new Crop(crop.m_cropID, crop.m_temperature, \
                             crop.m_moisture, crop.m_time, crop.m_type);
    // cout << "Adding new object to heap." << endl;
    m_heap = mergeHeaps(m_heap, newCrop);
    m_size++;
    return true;
  }
  return false;
}

// Name:numCrops()
// Description: Returns number of crops
// Preconditions: None
// Postconditions: Returns number of crops.
int Region::numCrops() const {
  return m_size;
}

// Name:getPriorityFn()
// Description: Returns priority function
// Preconditions: None
// Postconditions: Returns priority function
prifn_t Region::getPriorityFn() const {
  return m_priorFunc;
}

// Name: getNextCrop()
// Description: Deletes node at root, then return the new head.
// Preconditions: At least one node exists.
// Postconditions: Returns the new head. Not sure what happens if nullptr.
Crop Region::getNextCrop() {
  if (!m_heap){
    // Throw exception error if queue is empty.
    throw out_of_range("Queue is empty.");
  }
  // Delete the top node (highest priority)
  Crop* toDelete = m_heap;
  Crop* leftChild = m_heap->m_left;
  Crop* rightChild = m_heap->m_right;
  if ((!leftChild) && (!rightChild)){
    Crop thisCrop = *m_heap;
    m_size--;
    delete toDelete;
    m_heap = nullptr;
    return thisCrop;
  }
  delete toDelete;
  m_size--;
  // Returns the new highest priority crop.
  m_heap = mergeHeaps(leftChild, rightChild);
  return *m_heap;
}

// Name: mergeHeaps()
// Description: Merges two heaps to each other
// Preconditions: Two Crop heaps exist.
// Postconditions: One node gets the nodes from both heaps.
Crop* Region::mergeHeaps(Crop* node1, Crop* node2){
  if (!node1){
    return node2;
  }
  if (!node2){
    return node1;
  }
  if (m_heapType == MINHEAP){
    if (m_priorFunc(*node1) > m_priorFunc(*node2)){
      swapNodes(node1, node2);
    }
  } else if (m_heapType == MAXHEAP){
    if (m_priorFunc(*node1) < m_priorFunc(*node2)){
      swapNodes(node1, node2);
    }
  } else {
    return nullptr;
  }
  if (m_structure == LEFTIST){
    node1->m_right = mergeHeaps(node1->m_right, node2);
    if (!node1->m_left){
      node1->m_left = node1->m_right;
      node1->m_right = nullptr;
      node1->m_npl = 0;
    } else {
      if ((node1->m_right) && (node1->m_left->m_npl < node1->m_right->m_npl)){
        swapNodes(node1->m_left, node1->m_right);
      }
      node1->m_npl = updateNPL(node1);
    }
  } else if (m_structure == SKEW){
    swapNodes(node1->m_left, node1->m_right);
    node1->m_left = mergeHeaps(node1->m_left, node2);
  }
  // Consider throwing in error if skew is incorrect.
  return node1;
}

// Name: updateNPL()
// Description: Calculates NPL values for each node
// Preconditions: The heap is currently a leftist heap.
// Postconditions: NPL values for each crop is corrected.
int Region::updateNPL(Crop* root){
  if (!root){
    // If the root doesn't exist, return 0.
    return 0;
  }
  if ((!root->m_left) || (!root->m_right)){
    // If it doesn't have both children, NPL = 0;
    root->m_npl = 0;
    return 0;
  }
  // cout << root << " " << root->m_left << " " << root->m_right << endl;
  // Otherwise, the NPL is the number of nodes/edges it takes to get to null.
  root->m_npl = min(updateNPL(root->m_left), updateNPL(root->m_right)) + 1;
  return root->m_npl;
}

// Name: swapNodes()
// Description: Switches the locations of each nodes.
// Preconditions: Two nodes of Crops exist
// Postconditions: Each use of one Crop will instead have the other.
void Region::swapNodes(Crop*& NodeA, Crop*& NodeB) {
    Crop* temp = NodeA;
    NodeA = NodeB;
    NodeB = temp;
}

// Name: setPriorityFunction()
// Description: Changes the heapType, along with the priority function.
// Preconditions: Region exists.
// Postconditions: Region's priority function is altered. (Min <-> Max, etc.)
void Region::setPriorityFn(prifn_t priFn, HEAPTYPE heapType) {
  m_priorFunc = priFn;
  m_heapType = heapType;
  Crop *newRoot = nullptr;
  // Restructure the heap afterwards.
  restructureHeap(m_heap, newRoot);
  m_heap = newRoot;
}

// Name: setStructure()
// Description: Changes heap structure and restructures heap to match.
// Preconditions: Region exists
// Postconditions: Region's structure is altered, along with its heap.
void Region::setStructure(STRUCTURE structure){
  m_structure = structure;
  Crop *newRoot = nullptr;
  // Restructure the heap here.
  restructureHeap(m_heap, newRoot);
  m_heap = newRoot;
}

// Name: getStructure()
// Description: Gets heap structure
// Preconditions: Region exists.
// Postconditions: Heap structure is returned.
STRUCTURE Region::getStructure() const {
  return m_structure;
}

// Name: getHeapType()
// Description: Gets heap type
// Preconditions: Region exists
// Postconditions: Heap Type is returned.
HEAPTYPE Region::getHeapType() const {
  return m_heapType;
}

// Name: restructureHeap
// Description: Recreates heap with a changed structure.
// Preconditions: None
// Postconditions: Heap is recreated.
void Region::restructureHeap(Crop*& root, Crop *&newRoot){
   /*
    1. Use Crop*&
    2. Return if nullptr
    3. Store left and right references as Crop*
    4. Set Crop's actual m_left/m_right to nullptr.
    5. Merge m_heap with Crop.
    6. Use Function with the left and right references.
    */
  if (!root){
    return;
  }
  restructureHeap(root->m_left, newRoot);
  restructureHeap(root->m_right, newRoot);
  root->m_left = nullptr;
  root->m_right = nullptr;
  newRoot = mergeHeaps(newRoot, root);
}

// Name: printCropsQueue()
// Description: Prints contents of m_heap
// Preconditions: Region exists, with at least one Crop in m_heap.
// Postconditions: Heap content is printed.
void Region::printCropsQueue() const {
  // Prints queue contents using pre-order traversal.
  printCrops(m_heap);
}

// Name: printCrops()
// Description: Recursive helper function for printCropsQueue()
// Preconditions: A Crop exists.
// Postconditions: Crop content is printed, and passed onto its children.
void Region::printCrops(Crop* root) const{
  if (!root){
    return;
  }
  cout << "[" << m_priorFunc(*root) << "] " << *root << endl;
  if (root->m_left){
    printCrops(root->m_left);
  }
  if (root->m_right){
    printCrops(root->m_right);
  }
}

// Name: dump()
// Description: Displays Region Contents
// Preconditions: None
// Postconditions: Region content is printed.
void Region::dump() const {
  if (m_size == 0) {
    cout << "Empty heap.\n" ;
  } else {
    cout << "Region " << m_regPrior << ": => ";
    dump(m_heap);
  }
  cout << endl;
}

// Name: dump()
// Description: Recursive helper function for dump
// Preconditions: Crop exists
// Postconditions: Displays crop's priority and ID, along with its children.
void Region::dump(Crop *pos) const {
  if ( pos != nullptr ) {
    cout << "(";
    dump(pos->m_left);
    if (m_structure == SKEW)
        cout << m_priorFunc(*pos) << ":" << pos->m_cropID;
    else
        cout << m_priorFunc(*pos) << ":" << pos->m_cropID << ":" << pos->m_npl;
    dump(pos->m_right);
    cout << ")";
  }
}

// Name: operator<<
// Description: Prints contents of crop object
// Preconditions: Crop exists.
// Postconditions: Crop content is printed.
ostream& operator<<(ostream& sout, const Crop& crop) {
  sout << "Crop ID: " << crop.getCropID() 
        << ", current temperature: " << crop.getTemperature()
        << ", current soil moisture: " << crop.getMoisture() << "%"
        << ", current time: " << crop.getTimeString()
        << ", plant type: " << crop.getTypeString();
  return sout;
}

//////////////////////////////////////////////////////////////

// Name: Irrigator()
// Description: Creates Irrigator object
// Preconditions: None
// Postconditions: An empty Irrigator is created.
Irrigator::Irrigator(int size){
  m_capacity = size;
  m_size = 0;
  m_heap = new Region[size + 1];
}

// Name: ~Irrigator()
// Description: Deallocates memory within Irrigator
// Preconditions: None
// Postconditions: An empty Region is created.
Irrigator::~Irrigator(){
    delete[] m_heap;
    m_heap = nullptr;
    m_size = 0;
    m_capacity = 0;
}

// Name: addRegion()
// Description: Adds Region object to Irrigator
// Preconditions: Region object exists, and Irrigator is not full.
// Postconditions: Region object is added to the Irrigator's heap.
bool Irrigator::addRegion(Region & aRegion){
  if ((m_size + 1) < m_capacity){
    m_size++;
    m_heap[m_size] = aRegion;
    bubbleUp(m_size);
    return true;
  } else {
    return false;
  }
}

// Name: getRegion()
// Description: Removes the region with the most priority.
// Preconditions: Irrigator exists with at least one Region.
// Postconditions: First region is removed from the heap.
bool Irrigator::getRegion(Region & aRegion){
  // Removes region with the most priority.
  if (m_size == 0){
      // Consider throwing underflow error
      return false;
  }
  aRegion = m_heap[ROOTINDEX];
  m_heap[ROOTINDEX] = m_heap[m_size];
  m_size--;
  bubbleDown(ROOTINDEX);
  return true;
}

// Name: getNthRegion()
// Description: Removes the region with nth priority.
// Preconditions: Irrigator exists with at least n regions.
// Postconditions: That region is removed from the heap.
bool Irrigator::getNthRegion(Region & aRegion, int n){
  // Removes region with nth priority.
  if ((n <= 0) || (n > m_size) || (m_size == 0)){
      // Consider throwing an error.
      return false;
  }
  // Dequeues Regions until n
  Region *tempArray = new Region[n];
  storeRegions(tempArray, n);
  // Removes Region n
  aRegion = m_heap[ROOTINDEX];
  m_heap[ROOTINDEX] = m_heap[m_size];
  m_size--;
  bubbleDown(ROOTINDEX);
  reinsertRegions(tempArray, n);
  delete[] tempArray;
  return true;
}

// Name: dump()
// Description: Prints contents of the region at root index.
// Preconditions: None
// Postconditions: An empty Region is created.
void Irrigator::dump(){
    dump(ROOTINDEX);
    cout << endl;
}

// Name: dump()
// Description: Recursive Helper Function for dump() above.
// Preconditions: None.
// Postconditions: Region's priority is printed out properly.
void Irrigator::dump(int index){
    if (index <= m_size){
        cout << "(";
        dump(index*2);
        cout << m_heap[index].m_regPrior;
        dump(index*2 + 1);
        cout << ")";
    }
}

// Name: setPriorityFn()
// Description: Sets the priority function of a specific Region.
// Preconditions: At least n Regions are stored in Irrigator.
// Postconditions: That chosen region is restructured.
bool Irrigator::setPriorityFn(prifn_t priFn, HEAPTYPE heapType, int n){
  // Sets the priority function and heaptype of the Region at index n.
    if ((n <= 0) || (n > m_size)){
      return false;
    }
    Region *tempArray = new Region[n-1];
    storeRegions(tempArray, n-1);
    m_heap[ROOTINDEX].setPriorityFn(priFn, heapType);
    reinsertRegions(tempArray, n-1);
    delete[] tempArray;
    return true;
}

void Irrigator::storeRegions(Region *arr, int n){
  for (int i = 0; i < n; i++){
    // Dequeues n-1 Regions from Irrigator
    arr[i] = m_heap[ROOTINDEX];
    m_heap[ROOTINDEX] = m_heap[m_size];
    m_size--;
    bubbleDown(ROOTINDEX);
  }
}
void Irrigator::reinsertRegions(Region *arr, int n){
    for (int i = 0; i < n; i++){
        addRegion(arr[i]);
    }
}

// Name: setStructure()
// Description: Sets the structure of a specific Region.
// Preconditions: At least n Regions are stored in Irrigator.
// Postconditions: A chosen region is restructured.
bool Irrigator::setStructure(STRUCTURE structure, int n){
    // Sets the structure of the Region at index n.
    // No removed Regions, put all of them back.
    // Dequeue n-1 times, change structure, put dequeued Regions back in
    if ((n <= 0) || (n > m_size)){
        return false;
    }
    Region *tempArray = new Region[n];
    storeRegions(tempArray, n);
    m_heap[ROOTINDEX].setStructure(structure);
    reinsertRegions(tempArray, n);
    delete[] tempArray;
    return true;
}

// Name: getCrop()
// Description: Shifts Region down to correct index.
// Preconditions: Region was recently removed.
// Postconditions: Irrigator is resorted properly.
bool Irrigator::getCrop(Crop & aCrop){
  // Dequeues the highest priority Crop from the highest priority Region
  // If it works, returns true;
  // If there are empty Region objects with a higher priority in the way,
  // delete them as well.
  // How do I know if they're empty?
    if (m_size == 0){
        return false;
    }
    Region firstRegion = m_heap[ROOTINDEX];
    if ((firstRegion.m_structure == NOSTRUCT) || \
        (firstRegion.m_heapType == NOTYPE)){ // Consider Regions with size 0
        while ((firstRegion.m_structure == NOSTRUCT) || \
              (firstRegion.m_heapType == NOTYPE)){
            // If it's an empty object, remove until there isn't one.
            m_heap[ROOTINDEX] = m_heap[m_size];   
            m_size--;
            bubbleDown(ROOTINDEX);
            firstRegion = m_heap[ROOTINDEX];
        }
    }
    if (!firstRegion.m_heap){
        // If there is no heap, you can't get the crop from it.
        return false;
    }
    try {
        firstRegion.getNextCrop();
        return true;
    } catch (const std::out_of_range& rangeErr){
        // cerr << rangeErr.what() << endl;
        return false;
    }
    // Return false to catch all.
    return false;
}

// Name: bubbleDown()
// Description: Shifts Region down to correct index.
// Preconditions: Region was recently removed.
// Postconditions: Irrigator is resorted properly.
void Irrigator::bubbleDown(int index){
    int smallest = index;
    int leftChild = 2 * index;
    int rightChild = 2 * index + 1;

    if ((leftChild <= m_size) && \
      (m_heap[leftChild].m_regPrior < m_heap[smallest].m_regPrior)) {
        smallest = leftChild;
    }

    if ((rightChild < m_size) && \
      (m_heap[rightChild].m_regPrior < m_heap[smallest].m_regPrior)){
        smallest = rightChild;
    }

    if (smallest != index) {
        swapRegions(m_heap[index], m_heap[smallest]);
        bubbleDown(smallest);
    }
}

// Name: bubbleUp()
// Description: Shifts Region up to correct index.
// Preconditions: Region was recently inserted.
// Postconditions: Irrigator is resorted properly.
void Irrigator::bubbleUp(int index){
    if (index == ROOTINDEX){
        return;
    }
    int parentIndex = index / 2;
    if (m_heap[index].m_regPrior < m_heap[parentIndex].m_regPrior){
        swapRegions(m_heap[index], m_heap[parentIndex]);
    }
    bubbleUp(parentIndex);
}

// Name: swapRegions()
// Description: Changes Region objects to match each other.
// Preconditions: Two Regions exist.
// Postconditions: One Region is equal to the other, and vice versa.
void Irrigator::swapRegions(Region& RegionA, Region& RegionB) {
    Region temp = RegionA;
    RegionA = RegionB;
    RegionB = temp;
}
