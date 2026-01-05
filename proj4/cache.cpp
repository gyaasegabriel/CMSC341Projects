// CMSC 341 - Fall 25 - Project 4
#include "cache.h"

// Name: Cache()
// Description: Creates an empty cache object.
// Preconditions: None
// Postconditions: Cache object is created.
Cache::Cache(int size, hash_fn hash, prob_t probing = DEFPOLCY){
    m_hash = hash;
    m_newPolicy = probing;
    // Current Table Variables
    // m_currentTable is an array of Person pointers.
    // Ensures that the Cap is a proper size.
    if (size < MINPRIME){
        m_currentCap = MINPRIME;
    } else if (size > MAXPRIME){
        m_currentCap = MAXPRIME;
    } else {
        if (isPrime(size)){
            m_currentCap = size;
        } else {
            m_currentCap = findNextPrime(size);
        }
    }
    m_currentTable = new Person*[m_currentCap](); // () initializes the array
    m_currentSize = 0;
    m_currNumDeleted = 0;
    m_currProbing = probing;
    // Old Table Variables
    m_oldTable = nullptr;
    m_oldCap = 0;
    m_oldSize = 0;
    m_oldNumDeleted = 0;
    m_oldProbing = DEFPOLCY;
    m_transferIndex = 0;
}

// Name: ~Cache
// Description: Deallocates data within Cache
// Preconditions: Cache object exists
// Postconditions: Cache data is deallocated.
Cache::~Cache(){
    // Destructor (Come back to this later)
    // Delete objects from within tables.
    if (m_currentTable){
        for (int i = 0; i < m_currentCap; i++){
            delete m_currentTable[i];
        }
        delete[] m_currentTable;
    }
    if (m_oldTable){
        for (int i = 0; i < m_oldCap; i++){
            delete m_oldTable[i];
        }
        delete[] m_oldTable;
    }
}

// Name: changeProbPolicy
// Description: Changes collision policy of the table
// Preconditions: Cache exists
// Postconditions: Policy is changed.
void Cache::changeProbPolicy(prob_t policy){
    // If user requests a policy change, store it in m_newPolicy.
    m_newPolicy = policy;
}

// Name: insert()
// Description: Checks for incremental rehashing and then inserts a new person
// Preconditions: Cache exists
// Postconditions: A person is added to the cache's map, and possibly rehashed.
bool Cache::insert(Person person){
    // Cannot insert a duplicate object.
    // Gets the index of the available hash.
    // Attempts to find a duplicate.
    // Checks for rehashing to prevent infinite recursion.
    if ((m_transferIndex > 0) && (m_oldTable)){
        // Incrementally rehash the table.
        addRehash();
    }
    return insertPerson(person);
}

// Name: insertPerson
// Description: Adds a person into the cache
// Preconditions: Cache exists
// Postconditions: Adds person to hash. Also rehashes if needed.
bool Cache::insertPerson(Person person){
    if ((person.getID() < MINID) || (person.getID() > MAXID)){
        return false;
    }
    if ((findIndex(person.m_key, person.m_id, \
        m_currentTable, m_currentCap, m_currProbing)) != -1){
        return false;
    }
    int index = m_hash(person.getKey()) % m_currentCap;
    for (int i = 0; i < m_currentCap; i++){
        if (!m_currentTable[index]){
            m_currentTable[index] = \
            new Person(person.getKey(), person.getID(), true);
            m_currentSize++;
            if ((lambda() >= 0.5) && (!m_oldTable)){
                startRehash();
            }
            return true;
        }
        if (m_currentTable[index]->m_used == false){
            // If m_used is false, set the key and ID,
            *m_currentTable[index] = person;
            m_currentTable[index]->setUsed(true);
            m_currNumDeleted--;
            m_currentSize++;
            if ((lambda() >= 0.5) && (!m_oldTable)){
                startRehash();
            }
            return true;
        } 
        if (m_currProbing == QUADRATIC){
            index = quadProbe(person.m_key, i, m_currentCap);
        } else if (m_currProbing == LINEAR){
            index = linearProbe(person.m_key, i, m_currentCap);
        } else {
            index = doubleHashProbe(person.m_key, i, m_currentCap);
        }
    }
    return false;
}

// Hash Functions

// Name: linearProbe()
// Description: Calculates the next location with a linear equation
// Preconditions: Person is inputted
// Postconditions: Key is placed in the correct spot.
int Cache::linearProbe(const string str, int index, int capacity) const{
    int newIndex = ((m_hash(str) % capacity) + index) % capacity;
    return newIndex;
}

// Name: quadProbe()
// Description: Calculates the next location with a quadratic equation.
// Preconditions: Person is inputted
// Postconditions: Key is placed in the correct spot.
int Cache::quadProbe(const string str, int index, int capacity) const{
    int newIndex = ((m_hash(str) % capacity) + (index*index)) % capacity;
    return newIndex;
}

// Name: doubleHashProbe()
// Description: Calculates the next location with a double hash function.
// Preconditions: Person is inputted
// Postconditions: Key is placed in the correct spot.
int Cache::doubleHashProbe(const string str, int index, int capacity)const{
    int newIndex = ((m_hash(str) % capacity) + index * (11-(m_hash(str) % 11)))\
    % capacity;
    return newIndex;
}

// Name: remove()
// Description: Marks a spot in the hash table as usable.
// Preconditions: A person exists in the hash table.
// Postconditions: It is "removed" by setting m_used to false.
bool Cache::remove(Person person){
    if ((person.getID() < MINID) || (person.getID() > MAXID)){
        return false;
    }
    if ((m_transferIndex > 0) && (m_oldTable)){
        // Incrementally rehash the table.
        addRehash();
    }
    int index = findIndex(person.getKey(), person.getID(), m_currentTable, \
    m_currentCap, m_currProbing);
    if ((index != -1) && (m_currentTable[index])){
        m_currentTable[index]->setUsed(false);
        m_currNumDeleted++;
    } else if ((m_oldTable)){
        // Tries m_oldTable is it exists.
      index = findIndex(person.getKey(), person.getID(), m_oldTable, m_oldCap,\
       m_oldProbing);
      if ((index != -1) && (m_oldTable[index])){
        m_oldTable[index]->setUsed(false);
        m_oldNumDeleted++;
      }
    } else {
        return false;
    }
    if ((deletedRatio() > 0.8) && (!m_oldTable)){
        startRehash();
    }
    return true;
}

// Name: findIndex
// Description: Locates the index of a Person in a table
// Preconditions: Person exists
// Postconditions: Returns its index in the hash table. -1 is returned if it
//                 doesn't exist.
int Cache::findIndex(const string key, int ID, Person** table, \
    int capacity, prob_t policy) const{
    int index = m_hash(key) % capacity;
    for (int i = 0; i < capacity; i++){
        if (!table[index]){
            return -1;
        }
        if ((table[index]->m_key == key) && (table[index]->m_id == ID)){
            return index;
        }
        if (policy == QUADRATIC){
            index = quadProbe(key, i, capacity);
        } else if (policy == LINEAR){
            index = linearProbe(key, i, capacity);
        } else {
            index = doubleHashProbe(key, i, capacity);
        }
    }
    return -1;
}

// Name: getPerson()
// Description: Finds a person with the hash table.
// Preconditions: Person exists in hash table.
// Postconditions: Person returned if found. Otherwise, returns empty object.
const Person Cache::getPerson(string key, int ID) const{
    int index = \
    findIndex(key, ID, m_currentTable, m_currentCap, m_currProbing);
    if ((index != -1) && (m_currentTable[index]) && (m_currentTable[index]->m_used)){
        return *m_currentTable[index];
    } else if (m_oldTable){
        // Checks m_oldTable if it exists.
        index = findIndex(key, ID, m_oldTable, m_oldCap, m_oldProbing);
        if ((index != -1) && (m_oldTable[index]) && (m_oldTable[index]->m_used)){
            return *m_oldTable[index];
        }
    }
    return Person();
}

// Name: updateID()
// Description: Updates a select Person's ID
// Preconditions: The person exists
// Postconditions: That person's ID is updated.
bool Cache::updateID(Person person, int ID){
    // Update with findIndex.
    int index = findIndex(person.m_key, person.m_id, \
        m_currentTable, m_currentCap, m_currProbing);
    if (index != -1){
        // Otherwise, mark it as usable. 
        m_currentTable[index]->setID(ID);
        return true;
    } else if (m_oldTable){
        index = findIndex(person.m_key, person.m_id, m_oldTable, \
            m_oldCap, m_oldProbing);
        if (index != -1){
            m_oldTable[index]->setID(ID);
            return true;
        }
    }
    // If it doesn't exist, return false.
    return false;
}

// Name: lambda()
// Description: Returns load factor.
// Preconditions: Cache exists with at least one entry.
// Postconditions: Cache's load factor is returned as a float.
float Cache::lambda() const {
      // Returns load factor of current hash table.
      return (((float) m_currentSize + (float) m_currNumDeleted) / \
      (float) m_currentCap);
}

// Name: deletedRatio()
// Description: Returns deleted ratio
// Preconditions: Cache exists with at least one entry.
// Postconditions: Cache's deleted ratio is returned as a float.
float Cache::deletedRatio() const {
    // Returns deleted ratio of hash table.
    return ((float) m_currNumDeleted / (float) m_currentSize);
}

// Name: startRehash()
// Description: Initializes the first rehash after triggered by insertion/deletion.
// Preconditions: lambda > 0.5 or deletedRatio > 0.8
// Postconditions: Moves over variables, and starts incremental rehash.
void Cache::startRehash(){
    m_oldTable = m_currentTable;
    m_oldCap = m_currentCap;
    m_oldSize = m_currentSize;
    m_oldNumDeleted = m_currNumDeleted;
    m_oldProbing = m_currProbing;
    m_currentCap = findNextPrime((m_currentSize - m_currNumDeleted) * 4);
    m_currentSize = 0;
    m_currentTable = new Person*[m_currentCap]();
    m_currNumDeleted = 0;
    m_currProbing = m_newPolicy;
    m_transferIndex = 0;
    addRehash();
}

// Name: addRehash()
// Description: Incremental rehashing
// Preconditions: Table is being rehashed.
// Postconditions: Continues/Finishes Incremental Rehashing.
void Cache::addRehash(){
    int items = floor(m_oldCap / 4);
    if (((float)m_transferIndex / (float)m_oldCap) >= 0.75){
        items = m_oldCap - m_transferIndex;
    }
    for (int i = 0; \
        ((i < items) && (m_transferIndex < m_oldCap)); i++, m_transferIndex++){
        if ((m_oldTable[m_transferIndex]) && \
        (m_oldTable[m_transferIndex]->m_used )){
            insertPerson(*m_oldTable[m_transferIndex]);
            m_oldTable[m_transferIndex]->m_used = false;
            m_oldNumDeleted++;
        }
    }
    if (m_oldNumDeleted == m_oldSize){
        for (int i = 0; i < m_oldCap; i++){
            delete m_oldTable[i];
        }
        delete[] m_oldTable;
        m_oldTable = nullptr;
        m_oldCap = 0;
        m_oldSize = 0;
        m_oldNumDeleted = 0;
        m_transferIndex = 0;
    }
}

// Name: dump()
// Description: Prints cache contents.
// Preconditions: None
// Postconditions: Hash Table contents are printed.
void Cache::dump() const {
    cout << "Dump for the current table: " << endl;
    if (m_currentTable != nullptr)
        for (int i = 0; i < m_currentCap; i++) {
            cout << "[" << i << "] : " << m_currentTable[i] << endl;
        }
    cout << "Dump for the old table: " << endl;
    if (m_oldTable != nullptr)
        for (int i = 0; i < m_oldCap; i++) {
            cout << "[" << i << "] : " << m_oldTable[i] << endl;
        }
}

// Name: isPrime()
// Description: Checks if a number is a prime number
// Preconditions: None
// Postconditions: Number is deemed prime or not.
bool Cache::isPrime(int number){
    bool result = true;
    for (int i = 2; i <= number / 2; ++i) {
        if (number % i == 0) {
            result = false;
            break;
        }
    }
    return result;
}

// Name: findNextPrime()
// Description: Finds the next prime for rehashing
// Preconditions: None
// Postconditions: Next prime number (within MINPRIME-MAXPRIME) is returned.
int Cache::findNextPrime(int current){
    //we always stay within the range [MINPRIME-MAXPRIME]
    //the smallest prime starts at MINPRIME
    if (current < MINPRIME) current = MINPRIME-1;
    for (int i=current; i<MAXPRIME; i++) { 
        for (int j=2; j*j<=i; j++) {
            if (i % j == 0) 
                break;
            else if (j+1 > sqrt(i) && i != current) {
                return i;
            }
        }
    }
    //if a user tries to go over MAXPRIME
    return MAXPRIME;
}