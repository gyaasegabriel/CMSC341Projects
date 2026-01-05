#include "booktree.h"
using namespace std;
/********************************************
 ** File: mytest.cpp
 ** Project: CMSC 341, Project 2 Fall 2025
 ** Author: Gabriel Gyaase
 ** Date: 10/13/2025
 ** Section: 3
 ** Email: ggyaase1@umbc.edu
 **
 ** This file will be where I perform multiple
 ** tests for normal, edge and error cases to
 ** ensure that the book AVL trees and splay
 ** tree that I created work properly.
 ********************************************/

class Tester{
public:
    // Test function declarations
    // Booktree (Splay Tree) Functions
    // findFrequency()
    bool findFrequencyNormalTest(); // Node that exists in BookTree
    bool findFrequencyEdgeTest(); // m_root of BookTree
    bool findFrequencyErrorTest(); // Node doesn't exist
    // searchCount()
    bool searchCountNormalTest(); // Node in BookTree
    bool searchCountEdgeTest(); // m_root (should return 0)
    bool searchCountErrorTest(); // Node doesn't exist (Should return the 
    //                              height of the tree)
    // Splay Post-Insertion Test
    bool splayInsertionTest();
    // BST Confirmation Test
    bool splayBSTCheckTest();

    // WordTree (AVL Tree) Functions
    // find()
    bool findWordNormalTest(); // Word is In the WordTree
    bool findWordErrorTest(); // Word is not in the WordTree
    // remove()
    bool removeWordNormalTest(); // Word that exists within WordTree
    bool removeWordErrorTest(); // Word is not within wordTree
    // AVL Balance Test (Post-Insertion)
    bool isAVLInsertion();
    // BST Balance Test (Post-Insertion)
    bool isBSTInsertion();
    // AVL Balance Test (Post-Removal)
    bool isAVLDeletion();
    // BST Balance Test (Post-Removal)
    bool isBSTDeletion();
    // Helper function that checks if BST properties are true.
    bool BSTCheck(Node* node);
    bool BSTCheck(BNode* node);
    // Helper function that checks if AVL properties are true.
    bool AVLCheck(Node* node);
    // Helper function that outputs the result for simplicity.
    void showResult(string test, bool result);
private:
};
// Booktree (Splay Tree) Functions
// findFrequency()

// Name: findFrequencyNormalTest()
// Description: Attempts to find the frequency of an existing node.
// Preconditions: None
// Postconditions: Test should return true.
bool Tester::findFrequencyNormalTest(){ // Node that exists in BookTree
    BookTree aTree;
    for (int i = 0; i < 300; i++){
        aTree.insert(to_string(i), "Charles Dickens' Great Expectations",\
            "I give Pirrip as my fathers family name on the authority of his tombstone and my sister Mrs Joe Gargery  who married the blacksmith As I never saw my father or my mother and never saw any likeness of either of them for their days were long before the days of photographs my first fancies regarding what they were like were unreasonably derived from their tombstones The shape of the letters on my fathers gave me an odd idea that he was a square stout dark man with curly black hair From the character and turn of the inscription Also Georgiana Wife of the Above I drew a childish conclusion that my mother was freckled and sickly To five little stone lozenges each about a foot and a half long which were arranged in a neat row beside their grave and were sacred to the memory of five little brothers of mine who gave up trying to get a living exceedingly early in that universal struggle I am indebted for a belief I religiously entertained that they had all been born on their backs with their hands in their trousers pockets and had never taken them out in this state of existence");
    }
    // Case sensitive
    // "the" appears 8 times total
    int wordFrequency = aTree.findFrequency("1", "the");
    if ((wordFrequency == 8) && (aTree.m_root->m_title == "1")){
        return true;
    }
    return false;
}

// Name: findFrequencyEdgeTest()
// Description: Finds the frequency of the node at m_root
// Preconditions: None
// Postconditions: Test should return true.
bool Tester::findFrequencyEdgeTest(){ // m_root of BookTree
    BookTree aTree;
    for (int i = 0; i < 300; i++){
        aTree.insert(to_string(i), "Charles Dickens' Great Expectations",\
            "I give Pirrip as my fathers family name on the authority of his tombstone and my sister Mrs Joe Gargery  who married the blacksmith As I never saw my father or my mother and never saw any likeness of either of them for their days were long before the days of photographs my first fancies regarding what they were like were unreasonably derived from their tombstones The shape of the letters on my fathers gave me an odd idea that he was a square stout dark man with curly black hair From the character and turn of the inscription Also Georgiana Wife of the Above I drew a childish conclusion that my mother was freckled and sickly To five little stone lozenges each about a foot and a half long which were arranged in a neat row beside their grave and were sacred to the memory of five little brothers of mine who gave up trying to get a living exceedingly early in that universal struggle I am indebted for a belief I religiously entertained that they had all been born on their backs with their hands in their trousers pockets and had never taken them out in this state of existence");
    }
    Node* innerRoot = aTree.m_root->m_tree.m_root;
    int wordFrequency = aTree.findFrequency("1", innerRoot->getValue());
    if (wordFrequency > 0){
        return true;
    }
    return false;
}

// Name: findFrequencyErrorTest()
// Description: Attempts to find the frequency of a node that doesn't exist.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::findFrequencyErrorTest(){ // Node doesn't exist
    BookTree aTree;
    for (int i = 0; i < 300; i++){
        aTree.insert(to_string(i), "Charles Dickens' Great Expectations",\
            "I give Pirrip as my fathers family name on the authority of his tombstone and my sister Mrs Joe Gargery  who married the blacksmith As I never saw my father or my mother and never saw any likeness of either of them for their days were long before the days of photographs my first fancies regarding what they were like were unreasonably derived from their tombstones The shape of the letters on my fathers gave me an odd idea that he was a square stout dark man with curly black hair From the character and turn of the inscription Also Georgiana Wife of the Above I drew a childish conclusion that my mother was freckled and sickly To five little stone lozenges each about a foot and a half long which were arranged in a neat row beside their grave and were sacred to the memory of five little brothers of mine who gave up trying to get a living exceedingly early in that universal struggle I am indebted for a belief I religiously entertained that they had all been born on their backs with their hands in their trousers pockets and had never taken them out in this state of existence");
    }
    // Case sensitive
    // "hello" appears 0 times total
    int wordFrequency = aTree.findFrequency("1", "hello");
    if (wordFrequency == 0){
        return true;
    }
    return false;
}


// searchCount()
// Name: searchCountNormalTest()
// Description: Find the searchCount of a node in BookTree's WordTree
// Preconditions: None
// Postconditions: Should return True.
bool Tester::searchCountNormalTest(){ // Node in BookTree
    BookTree aTree;
    for (int i = 0; i < 300; i++){
        aTree.insert(to_string(i), "Charles Dickens' Great Expectations",\
            "I give Pirrip as my fathers family name on the authority of his tombstone and my sister Mrs Joe Gargery  who married the blacksmith As I never saw my father or my mother and never saw any likeness of either of them for their days were long before the days of photographs my first fancies regarding what they were like were unreasonably derived from their tombstones The shape of the letters on my fathers gave me an odd idea that he was a square stout dark man with curly black hair From the character and turn of the inscription Also Georgiana Wife of the Above I drew a childish conclusion that my mother was freckled and sickly To five little stone lozenges each about a foot and a half long which were arranged in a neat row beside their grave and were sacred to the memory of five little brothers of mine who gave up trying to get a living exceedingly early in that universal struggle I am indebted for a belief I religiously entertained that they had all been born on their backs with their hands in their trousers pockets and had never taken them out in this state of existence");
    }
    // The word "name" is three edges from the root node.
    int numEdges = aTree.searchCount("1", "name");
    if (numEdges == 3){
        return true;
    }
    return false;
}


// Name: searchCountEdgeTest()
// Description: Finds the searchCount of m_root, which should be 0.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::searchCountEdgeTest(){ // m_root (should return 0)
    BookTree aTree;  
    for (int i = 0; i < 300; i++){
        aTree.insert(to_string(i), "Charles Dickens' Great Expectations",\
            "I give Pirrip as my fathers family name on the authority of his tombstone and my sister Mrs Joe Gargery  who married the blacksmith As I never saw my father or my mother and never saw any likeness of either of them for their days were long before the days of photographs my first fancies regarding what they were like were unreasonably derived from their tombstones The shape of the letters on my fathers gave me an odd idea that he was a square stout dark man with curly black hair From the character and turn of the inscription Also Georgiana Wife of the Above I drew a childish conclusion that my mother was freckled and sickly To five little stone lozenges each about a foot and a half long which were arranged in a neat row beside their grave and were sacred to the memory of five little brothers of mine who gave up trying to get a living exceedingly early in that universal struggle I am indebted for a belief I religiously entertained that they had all been born on their backs with their hands in their trousers pockets and had never taken them out in this state of existence");
    }
    Node* innerRoot = aTree.m_root->m_tree.m_root;
    int numEdges = aTree.searchCount("1", innerRoot->getValue());
    if (numEdges == 0){
        return true;
    }
    return false;
}
// Name: searchCountErrorTest()
// Description: Attempts to find the search count of a nonexistent node.
// Preconditions: None
// Postconditions: Should Return True.
bool Tester::searchCountErrorTest(){ 
    // Node doesn't exist (Should return tree height)
    BookTree aTree;
    for (int i = 0; i < 300; i++){
        aTree.insert(to_string(i), "Charles Dickens' Great Expectations",\
            "I give Pirrip as my fathers family name on the authority of his tombstone and my sister Mrs Joe Gargery  who married the blacksmith As I never saw my father or my mother and never saw any likeness of either of them for their days were long before the days of photographs my first fancies regarding what they were like were unreasonably derived from their tombstones The shape of the letters on my fathers gave me an odd idea that he was a square stout dark man with curly black hair From the character and turn of the inscription Also Georgiana Wife of the Above I drew a childish conclusion that my mother was freckled and sickly To five little stone lozenges each about a foot and a half long which were arranged in a neat row beside their grave and were sacred to the memory of five little brothers of mine who gave up trying to get a living exceedingly early in that universal struggle I am indebted for a belief I religiously entertained that they had all been born on their backs with their hands in their trousers pockets and had never taken them out in this state of existence");
    }
    int numEdges = aTree.searchCount("1", "hello");
    int maxHeight = aTree.getTextTreeHeight("1") - 1;
    if (numEdges == maxHeight){
        return true;
    }
    cout << numEdges << aTree.getTextTreeHeight("1") << endl;
    return false;
}

// Splay Post-Insertion Test
// Name: splayInsertionTest()
// Description: Inserts multiple nodes, then splays each one to verify its
//              actually been splayed.
// Preconditions: None
// Postconditions: Should return true;
bool Tester::splayInsertionTest(){
    BookTree aTree;
    // Create Splay Tree
    for (int i = 0; i < 300; i++){
        aTree.insert(to_string(i), "Charles Dickens' Great Expectations",\
            "I give Pirrip as my fathers family name on the authority of his tombstone and my sister Mrs Joe Gargery  who married the blacksmith As I never saw my father or my mother and never saw any likeness of either of them for their days were long before the days of photographs my first fancies regarding what they were like were unreasonably derived from their tombstones The shape of the letters on my fathers gave me an odd idea that he was a square stout dark man with curly black hair From the character and turn of the inscription Also Georgiana Wife of the Above I drew a childish conclusion that my mother was freckled and sickly To five little stone lozenges each about a foot and a half long which were arranged in a neat row beside their grave and were sacred to the memory of five little brothers of mine who gave up trying to get a living exceedingly early in that universal struggle I am indebted for a belief I religiously entertained that they had all been born on their backs with their hands in their trousers pockets and had never taken them out in this state of existence");
    }
    // Splay each one individually, then check m_root's m_title. If it's wrong,
    // even once, return false.
    for (int i = 0; i < 300; i++){
        aTree.m_root = aTree.splay(aTree.m_root, to_string(i));
        if (aTree.m_root->m_title != to_string(i)){
            return false;
        }
    }
    // Returns true if splayed correctly.
    return true;
}


// BST Confirmation Test

// Name: BSTCheck()
// Description: Recursive Helper Function for splayBSTCheckTest
// Preconditions: A BNode exists
// Postconditions: Determines if that Bnode (and its children) are balanced.
bool Tester::BSTCheck(BNode* node){
    if ((!node) || ((!node->m_left) && (!node->m_right))){
        return true;
    }
    if (node->m_left){
        if (node->m_left->m_title >= node->m_title){
            return false;
        }
    }
    if (node->m_right){
        if (node->m_right->m_title <= node->m_title){
            return false;
        }
    }
    return (BSTCheck(node->m_left) && BSTCheck(node->m_right));
}

// Name: splayBSTCheckTest()
// Description: Creates a BookTree and verifies if its balanced.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::splayBSTCheckTest(){
    // Create Splay Tree
    BookTree aTree;
    for (int i = 0; i < 300; i++){
        aTree.insert(to_string(i), "Charles Dickens' Great Expectations",\
            "I give Pirrip as my fathers family name on the authority of his tombstone and my sister Mrs Joe Gargery  who married the blacksmith As I never saw my father or my mother and never saw any likeness of either of them for their days were long before the days of photographs my first fancies regarding what they were like were unreasonably derived from their tombstones The shape of the letters on my fathers gave me an odd idea that he was a square stout dark man with curly black hair From the character and turn of the inscription Also Georgiana Wife of the Above I drew a childish conclusion that my mother was freckled and sickly To five little stone lozenges each about a foot and a half long which were arranged in a neat row beside their grave and were sacred to the memory of five little brothers of mine who gave up trying to get a living exceedingly early in that universal struggle I am indebted for a belief I religiously entertained that they had all been born on their backs with their hands in their trousers pockets and had never taken them out in this state of existence");
    }
    return BSTCheck(aTree.m_root);
}

// WordTree (AVL Tree) Functions
// find()
// Name: findWordNormalTest()
// Description: Locates 50 words on the WordTree and gets their values.
// Preconditions: None 
// Postconditions: Should return true.
bool Tester::findWordNormalTest(){ // Word is In the WordTree
    WordTree theTree = WordTree();
    for (int i = 0; i < 300; i++){
        theTree.insert(to_string(i));
    }
    for (int i = 0; i < 50; i++){
        Node* chosenOne = theTree.find(to_string(i*3));
        if (chosenOne->getValue() != to_string(i*3)){
            return false;
        }
    }
    return true;
}

// Name: findWordErrorTest()
// Description: Attempts to locate a nonexistent word on the WordTree.
// Preconditions: None 
// Postconditions: Should return true.
bool Tester::findWordErrorTest(){ // Word is not in the WordTree
    WordTree theTree = WordTree();
    for (int i = 0; i < 300; i++){
        theTree.insert(to_string(i));
    }
    Node* findChosenOne = theTree.find("300");
    if (findChosenOne == nullptr){
        return true;
    }
    return false;
}

// remove()
// Name: removeWordNormalTest()
// Description: Removes a word from the AVL WordTree
// Preconditions: None
// Postconditions: Should Return True.
bool Tester::removeWordNormalTest(){// Word that exists within WordTree
    WordTree theTree = WordTree();
    for (int i = 0; i < 300; i++){
        theTree.insert(to_string(i));
    }
    bool removedWord = theTree.remove("1"); // Should return true
    if (removedWord){
        // Checks for the node existing if it's not there.
        Node* findChosenOne = theTree.find("1");
        if (findChosenOne == nullptr){
            return true;
        }
    }
    return false;
}

// Name: removeWordErrorTest()
// Description: Attempts to removes a nonexistent word from the WordTree
// Preconditions: None
// Postconditions: Should return true.
bool Tester::removeWordErrorTest(){  // Word is not within wordTree
    WordTree theTree = WordTree();
    for (int i = 0; i < 300; i++){
        theTree.insert(to_string(i));
    }
    // Should return false, as 300 isn't a Node.
    // No need to check for it existing, since it was never added.
    bool wordDeleted = theTree.remove("300");
    if (!wordDeleted){
        return true;
    }
    return false;
}


// Helper Functions for AVL and BST checks

// Name: BSTCheck
// Description: Recursive helper function
// Preconditions: Node exists
// Postconditions: A node and its children are check to see if they have BST
//                 properties.
bool Tester::BSTCheck(Node* node){
    if ((!node) || ((!node->m_left) && (!node->m_right))){
        // If it's a leaf node or nullptr, nothing here to check.
        return true;
    }
    if (node->m_left){
        // Left values cannot be more than or equal to the current node.
        if (node->m_left->getValue() >= node->getValue()){
            return false;
        }
    }
    if (node->m_right){
        // Right values cannot be less than or equal to the current node.
        if (node->m_right->getValue() <= node->getValue()){
            return false;
        }
    }
    // Recurses down left and right sides.
    return (BSTCheck(node->m_left) && BSTCheck(node->m_right));
}

// Name: AVLCheck()
// Description: Recursive helper function
// Preconditions: A Node exists
// Postconditions: A node and its children are checked for their balance.
bool Tester::AVLCheck(Node* node){
    int leftHeight = -1; // Height of left node (-1 if nullptr)
    int rightHeight = -1; // Height of right node (-1 if nullptr)
    if ((!node) || ((!node->m_left) && (!node->m_right))){
        // Leaf nodes are automatically balanced, since (-1)-(-1) = 0.
        // There's nothing to measure in a nullptr.
        return true;
    }
    if (node->m_left){
        // Takes height from left child.
        leftHeight = node->m_left->m_height;
    }
    if (node->m_right){
        // Takes height from right child.
        rightHeight = node->m_right->m_height;
    }
    if ((abs(leftHeight - rightHeight) > 1) && \
    (node->m_height != (max(leftHeight, rightHeight) + 1))){
        // If the heights differ by more than one, return false.
        // Also checks that the height is always one more than the node with
        // the higher height.
        return false;
    }
    // Recurses down the children to ensure properties are maintained.
    return (AVLCheck(node->m_left) && AVLCheck(node->m_right));
}


// AVL Balance Test (Post-Insertion)
// Name: isAVLInsertion()
// Description: Checks if a new WordTree is an AVL after multiple insertions.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::isAVLInsertion(){
    WordTree theTree = WordTree();
    for (int i = 0; i < 300; i++){
        theTree.insert(to_string(i));
    }
    // By definition, all AVL trees must also be BST trees.
    if (!BSTCheck(theTree.m_root)){
        return false; 
    }
    // Recurses to check
    return AVLCheck(theTree.m_root);
}

// BST Balance Test (Post-Insertion)
// Name: isBSTInsertion()
// Description: Checks if a new WordTree is BST after multiple insertions.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::isBSTInsertion(){
    WordTree theTree = WordTree();
    for (int i = 0; i < 300; i++){
        theTree.insert(to_string(i));
    }
    // Recurses to check
    return BSTCheck(theTree.m_root);
}

// AVL Balance Test (Post-Removal)
// Name: isAVLDeletion.
// Description: Checks if a new WordTree is still AVL after multiple deletions.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::isAVLDeletion(){
    WordTree theTree = WordTree();
    // Creates 300 Nodes
    for (int i = 0; i < 300; i++){
        theTree.insert(to_string(i));
    }
    // Deletes 50 Nodes
    for (int i = 0; i < 50; i++){
        theTree.remove(to_string(i*2));
    }
    // Recurses down root.
    return AVLCheck(theTree.m_root);
}

// AVL Balance Test (Post-Removal)
// Name: isBSTDeletion()
// Description: Checks if a new WordTree is still BST after multiple deletions.
// Preconditions: None
// Postconditions: Should return true.
bool Tester::isBSTDeletion(){
    WordTree theTree = WordTree();
    /// Creates 300 Nodes
    for (int i = 0; i < 300; i++){
        theTree.insert(to_string(i));
    }
    // Deletes 50 Nodes
    for (int i = 0; i < 50; i++){
        theTree.remove(to_string(i*2));
    }
    // Recurses down tree to check
    return BSTCheck(theTree.m_root);
}

// Name: showResult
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
    // findFrequency()
    tester.showResult("Word Occurence Normal Case", \
        tester.findFrequencyNormalTest());
    tester.showResult("Word Occurence Edge Case", \
        tester.findFrequencyEdgeTest());
    tester.showResult("Word Occurence Error Case", \
        tester.findFrequencyErrorTest());
    // searchCount()
    tester.showResult("Search Count Normal Case", \
        tester.searchCountNormalTest());
    tester.showResult("Search Count Edge Case", \
        tester.searchCountEdgeTest());
    tester.showResult("Search Count Error Case", \
        tester.searchCountErrorTest());

    // Splay Post-Insertion Test
    tester.showResult("BookTree Splay Property", \
        tester.splayInsertionTest());

    // BST Confirmation Test
    tester.showResult("Splay Tree BST Property", \
        tester.splayBSTCheckTest());

    // WordTree (AVL Tree) Functions
    // find()
    tester.showResult("Word Retrieval Normal Case", \
        tester.findWordNormalTest());
    tester.showResult("Word Retrieval Error Case",\
         tester.findWordErrorTest());
    // remove()
    tester.showResult("Word Removal Error Case", \
        tester.removeWordNormalTest());
    tester.showResult("Word Removal Error Case", \
        tester.removeWordErrorTest());
    // AVL Balance Test (Post-Insertion)
    tester.showResult("WordTree AVL Property (Pre-Removal)", \
        tester.isAVLInsertion());
    // BST Balance Test (Post-Insertion)
    tester.showResult("WordTree BST Property (Pre-Removal)", \
        tester.isBSTInsertion());
    // AVL Balance Test (Post-Removal)
    tester.showResult("WordTree AVL Property (Post-Removal)", \
        tester.isAVLDeletion());
    // BST Balance Test (Post-Removal)
    tester.showResult("WordTree BST Property (Post-Removal)", \
        tester.isBSTDeletion());
    return 0;
}