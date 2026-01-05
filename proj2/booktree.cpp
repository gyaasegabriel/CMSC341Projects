//UMBC - CSEE - CMSC 341 - Fall 2025 - Proj2
#include "booktree.h"

/********************************************
 ** File: booktree.cpp
 ** Project: CMSC 341, Project 2 Fall 2025
 ** Author: Gabriel Gyaase
 ** Date: 10/13/2025
 ** Section: 3
 ** Email: ggyaase1@umbc.edu
 **
 ** Creates the BookTree, WordTree and BNode
 ** objects, and the functions in order to
 ** manage each of those objects.
 ********************************************/

// Name: BookTree()
// Description: Creates a Booktree (Splay Tree) object.
// Preconditions: None.
// Postconditions: Creates a Booktree object with an empty root.
BookTree::BookTree(){
    m_root = nullptr;
}

// Name: ~BookTree()
// Description: Deallocates all memory in the splay tree.
// Preconditions: Booktree exists.
// Postconditions: All memory is deallcated.
BookTree::~BookTree(){
    deleteAllBNodes(m_root);
}

// Name: deleteAllNodes
// Description: Recursive post-order traversal
// Preconditions: Booktree has at least one node.
// Postconditions: All nodes are deallocated.
void BookTree::deleteAllBNodes(BNode* root){
    if (!root){
        return;
    } else {
        // Deletes all left nodes of root
        deleteAllBNodes(root->m_left);
	    root->m_left = nullptr;
        // Deletes all right nodes of root.
	    deleteAllBNodes(root->m_right);
	    root->m_right = nullptr;
        // Deallocates root.
	    delete root;
	    root = nullptr;
    }
}

// Name: loadData()
// Description: Adds new words into a book tree.
// Preconditions: A BookTree exists.
// Postconditions: A BookTree is populated with more words.
void BookTree::loadData(Book data[], int arrayLength){
    for (int i = 0; i < arrayLength; i++){
        insert(data[i].m_title, data[i].m_author, data[i].m_text);
    }
}

// Name: insert()
// Description: Adds a new node to BookTree
// Preconditions: BookTree exists
// Postconditions: A new node is added to the BookTree.
bool BookTree::insert(string title, string author, string text){
    // Splays node to add it straight from m_root.
    BNode* bookTitle = findBNode(m_root, title);
    m_root = splay(m_root, title);
    if (bookTitle){
        // If the book with that title already exists, return false.
        return false;
    } else {
        // If the book doesn't exist, recurse it into the BookTree.
        m_root = insertBNode(title, author, text);
        return true;
    }
}

// Name: insertBNode
// Description: 
// Preconditions:
// Postconditions:
BNode* BookTree::insertBNode(string title, string author, string text){
    if (!m_root){ 
        // Adds a new node if it's the first BNode
		return new BNode(title, author, text);
	}
    // Splays it and checks if the node exists if so, nothing to insert.
	m_root = splay(m_root, title);
	if (m_root->m_title == title){
		return m_root;
	}
    // If a new node is needed, create it.
	BNode* newNode = new BNode(title, author, text);
    // Places new Node in the correct spot based on its value.
	if (title < m_root->m_title){
		newNode->m_right = m_root;
		newNode->m_left = m_root->m_left;
		m_root->m_left = nullptr;
	} else {
		newNode->m_left = m_root;
		newNode->m_right = m_root->m_right;
		m_root->m_right = nullptr;
	}
    // newNode becomes the new node.
	m_root = newNode;
    return m_root;
}

// Name: findFrequency()
// Description: Splays node, then finds a word in it.
// Preconditions: The BNode exists.
// Postconditions: Returns the frequency of a certain word.
int BookTree::findFrequency(string title, string word){
	BNode* bookTitle = findBNode(m_root, title);
    m_root = splay(m_root, title);
    if (bookTitle){    
        return bookTitle->findFrequency(word);
    }
    return 0;
}

// Name: searchCount()
// Description: Finds how many nodes must be visited to get a certain word.
// Preconditions: A BNode with a m_tree containing at least one Node exists.
// Postconditions: Returns the number of visited nodes needed to find a word.
int BookTree::searchCount(string title, string word){
    // Use a recursive function to show how many nodes the book must visit to
    // get that node.
    // Checks if that node exists.
    BNode* bookTitle = findBNode(m_root, title);
    m_root = splay(m_root, title);
    if (bookTitle){
        return bookTitle->searchCount(word);
    }
    // If the Bnode doesn't exist, then it can't have the specified word.
    return 0;
}

// Name: getTextTreeHeight()
// Description: Gets height of a node.
// Preconditions: A BNode exists.
// Postconditions: Gets the height of the root.
int BookTree::getTextTreeHeight(string title){
	BNode* bookTitle = findBNode(m_root, title);
    m_root = splay(m_root, title);
    if (bookTitle){
        return bookTitle->getTextTreeHeight();
    }
    return 0;
}

// Name: getRootKey()
// Description: Returns root key
// Preconditions: m_root exists as a BNode
// Postconditions: Get the root key
string BookTree::getRootKey(){
	// implementation is provided
	// do not modify this function
	return m_root->m_title;
}

// Name: removeWord()
// Description: removes a word from the tree
// Preconditions: A Node with the selected word exists within Booktree.
// Postconditions: The word is removed from Booktree's WordTree.
bool BookTree::removeWord(string title, string word){
	BNode* bookTitle = findBNode(m_root, title);
    m_root = splay(m_root, title);
    if (bookTitle){
        return bookTitle->m_tree.remove(word);
    } else {
        return false;
    }
}

// Name: findBNode()
// Description: Helper function to locate a BNode
// Preconditions: BNode exists
// Postconditions: Returns BNode if found, curr if not
BNode* BookTree::findBNode(BNode* root, const string& title){
    BNode* curr = root;
    if (curr){
        if (curr->m_title == title){
            return curr;
        } else if (title < curr->m_title){
            return findBNode(curr->m_left, title);
        } else {
            return findBNode(curr->m_right, title);
        }
    }
    return curr;
}

// Name: splay()
// Description: Rearranges the BookTree splay tree
// Preconditions: A function is called in the splay tree
// Postconditions: The tree is sorted so that the targeted node becomes m_root.
BNode* BookTree::splay(BNode* node, const string& title){
    if ((!node) || (node->m_title == title)){
		return node;
	}
	if (title < node->m_title){
		if (!node->m_left){
            return node;
        }
		if (title < node->m_left->m_title){
			// Zig-Zig (Left-Left)
			node->m_left->m_left = splay(node->m_left->m_left, title);
			node = rightRotate(node);
		} else if (title > node->m_left->m_title){
			// Zig-Zag (Left-Right)
			node->m_left->m_right = splay(node->m_left->m_right, title);
			if (node->m_left->m_right){
				node->m_left = leftRotate(node->m_left);
			}
		}
	    // Final Right Rotation
	    return (node->m_left) ? rightRotate(node) : node;
	} else {
		if (!node->m_right){
            return node;
        }
		if (title > node->m_right->m_title){
			// Zig-Zig (Right-Right)
			node->m_right->m_right = splay(node->m_right->m_right, title);
			node = leftRotate(node);
		} else if (title < node->m_right->m_title){
			// Zig-Zag (Right-Left)
			node->m_right->m_left = splay(node->m_right->m_left, title);
			node->m_right = rightRotate(node->m_right);
		}
		// Final Left Rotation
		return (node->m_right) ? leftRotate(node) : node;
	}
    return node;
}

// Name: leftRotate()
// Description: Sets a BNode to be its right child's left child.
// Preconditions: A node and its right child node exist.
// Postconditions: Right child is the new head of the subtree.
BNode* BookTree::leftRotate(BNode* node){
    if (!node || !node->m_right){
        return node;
    }
    BNode* center = node->m_right;
    BNode* cLeft = center->m_left;
    center->m_left = node;
    node->m_right = cLeft;
    node = center;
    return center;
}

// Name: rightRotate()
// Description: Sets a BNode to be its left child's right child.
// Preconditions: A node and its left child exists.
// Postconditions: Left child becomes the new head of the subtree.
BNode* BookTree::rightRotate(BNode* node){
    if (!node || !node->m_left){
        return node;
    }
    BNode* center = node->m_left;
    BNode* cRight = center->m_right;
    center->m_right = node;
    node->m_left = cRight;
    node = center;
    return center;
}

// Name: dump()
// Description: Prints out the current splay tree
// Preconditions: WordTree exists
// Postconditions: None
void BookTree::dump(bool verbose) const{
    // cout << "m_root is " << m_root->m_title << endl;
	dumpHelper(m_root, verbose);
    cout << endl;
}

// Name: dumpHelper
// Description: Prints out AVL trees within the splay tree.
// Preconditions: WordTree exists
// Postconditions: None
void BookTree::dumpHelper(BNode* root, bool verbose) const{
    if (root != nullptr){
        if (verbose){
            cout << "(";
            dumpHelper( root->m_left, verbose );
            cout << root->m_title << ":" << root->m_author;
			root->m_tree.dump();
            dumpHelper( root->m_right, verbose );
            cout << ")";
        }
        else{
            cout << "(";
            dumpHelper( root->m_left, verbose );
            cout << root->m_title;
            dumpHelper( root->m_right, verbose );
            cout << ")";
        }
    }
}
///////////////////////////////////////////////////////////////////

// WordTree constructor is already included.
// WordTree is an AVL Tree, linked with a BNode.

// Name: minValueNode()
// Description: Recurses down m_left
// Preconditions: WordTree exists
// Postconditions: Gets the least value node
Node* WordTree::minValueNode(Node* node) const{
  Node* curr = node;
  while (curr->m_left != nullptr){
    curr = curr->m_left;
  }
  return curr;
}

// Name: maxValueNode()
// Description: Recurses down m_right
// Preconditions: WordTree exists
// Postconditions: Gets the highest value node
Node* WordTree::maxValueNode(Node* node) const{
  Node* curr = node;
  while (curr->m_right != nullptr){
    curr = curr->m_right;
  }
  return curr;
}

// Name: ~WordTree()
// Description: Deletes all allocated memory in WordTree
// Preconditions: None
// Postconditions: Deallocates the memory in the Word Tree function.
WordTree::~WordTree(){
  deleteAllNodes(m_root);
}

// Name: deleteAllNodes()
// Description: Recursive deallocation
// Preconditions: A node exists.
// Postconditions: All memory within the nodes are deallocated.
void WordTree::deleteAllNodes(Node* root){
  if (!root){
    return;
  } else {
    deleteAllNodes(root->m_left);
    root->m_left = nullptr;
    deleteAllNodes(root->m_right);
    root->m_right = nullptr;
    delete root;
    root = nullptr;
  }
}

// Name: find()
// Description: Locates a node
// Preconditions: Node exists
// Postconditions: Gets the node that has that word (or nullptr)
Node* WordTree::find(const string& word){
    return findNode(m_root, word);
}

// Name: findNode()
// Description: Recursive searching
// Preconditions: WordTree exists
// Postconditions: Returns the node specified by word, or nullptr.
Node* WordTree::findNode(Node* root, const string& word){
    Node* curr = nullptr;
    if (!root){
      return nullptr;
    }
    if (root){
        if (root->m_word == word){
            curr = root;
        } else if (word < root->m_word){
            curr = findNode(root->m_left, word);
        } else {
            curr = findNode(root->m_right, word);
        }
    }
    return curr;
}


// Name: remove()
// Description:
// Preconditions:
// Postconditions:
bool WordTree::remove(const string& word){
    Node* wordFound = find(word);
    Node* curr = nullptr;
    if (!wordFound){
        return false;
    } else {
        curr = removeNode(m_root, word);
    }
    if (curr){
        return true;
    }
    return false;
}

// Name: removeNode()
// Description:
// Preconditions:
// Postconditions:
Node* WordTree::removeNode(Node* root, const string& word){
    if (!root){
        // If root doesn't exist, return it.
        return root;
    }
    // Searches down tree to find node
    if (word < root->m_word){
        root->m_left = removeNode(root->m_left, word);
    } else if (word > root->m_word){
        root->m_right = removeNode(root->m_right, word);
    } else {
        // If the node is found, delete
        if ((root->m_left == nullptr) || (root->m_right == nullptr)){
            Node* curr = root->m_left ? root->m_left : root->m_right;
            if (!curr){
                // No Children
                curr = root;
                if (m_root == root){
                    if (m_root->m_left){
                        m_root = m_root->m_left;
                    } else if (m_root->m_right){
                        m_root = m_root->m_right;
                    } else {
                        m_root = nullptr;
                    }
                }
                root = nullptr;
            } else {
                // One Child
                *root = *curr;
            }
            delete curr;
        } else {
            // Two Children: Successor Method
            // Copies over data from the deleted node's successor node,
            // then deletes that node.
            Node* curr = minValueNode(root->m_right);
            root->m_word = curr->m_word;
            root->m_right = removeNode(root->m_right, curr->m_word);
        }
    }
    // If the root no longer exists, return root.
    if (!root){
        return root;
    }
    // Rebalances heights of all nodes, then checks for rotations.
    m_root->m_height = updateHeight(m_root);
    int balance = balanceFactor(root);
    if ((balance > 1) && (balanceFactor(root->m_left) >= 0)){
        // Left-Left
        return rightRotate(root);
    }
    if ((balance < -1) && (balanceFactor(root->m_right) <= 0)){
        // Right-Right
        return leftRotate(root);
    }
    if ((balance > 1) && (balanceFactor(root->m_left) < 0)){
        // Left-Right
        root->m_left = leftRotate(root->m_left);
        return rightRotate(root);
    }
    if ((balance < -1) && (balanceFactor(root->m_right) > 0)){
        // Right-Left
        root->m_right = rightRotate(root->m_right);
        return leftRotate(root);
    }
    return root;
}

// Name: insert()
// Description: Insertion base function
// Preconditions: WordTree exists, and word isn't already added.
// Postconditions: Word is added to the WordTree
void WordTree::insert(const string& word){
    Node* wordFound = find(word);
    // Attempts to find the target node
    if (!wordFound){
        // If the node isn't found, it doesn't exist
        // Creates a new node
        m_root = insertWord(m_root, word);
	    wordFound = find(word);
	    wordFound->m_count++;
        m_root->m_height = updateHeight(m_root);
    } else {
        // If the word is found, increment its frequency.
        wordFound->m_count++;
    }
}

// Name: insertWord()
// Description: Recursive insertion
// Preconditions: WordTree exists
// Postconditions: Word is added to the WordTree
Node* WordTree::insertWord(Node* node, const string& word){
    if (!node){
        // If the node doesn't exist, create a new node.
        // Also where the new node is added to the AVL tree
        return new Node(word);
    }
    // Node Traversal
    if (word < node->m_word){
        node->m_left = insertWord(node->m_left, word);
    } else if (word > node->m_word){
        node->m_right = insertWord(node->m_right, word);
    } else {
        // If the node exists, no need to insert it.
        return node;
    }
    // Updates height and applies rotations
    m_root->m_height = updateHeight(m_root);
    int balance = balanceFactor(node);
    if ((balance > 1) && (word < node->m_left->m_word)){
        // Left-Left
        return rightRotate(node);
    }
    if ((balance < -1) && (word > node->m_right->m_word)){
        // Right-Right
        return leftRotate(node);
    }
    if ((balance > 1) && (word > node->m_left->m_word)){
        // Right-Left
        node->m_left = leftRotate(node->m_left);
        return rightRotate(node);
    }
    if ((balance < -1) && (word < node->m_right->m_word)){
        // Left-Right
        node->m_right = rightRotate(node->m_right);
        return leftRotate(node);
    }
    return node;
}

// Name: searchCount()
// Description: Counts the number of nodes visited between two nodes.
// Preconditions: WordTree exists
// Postconditions: Returns t
int WordTree::searchCount(string word){
    return wordDepth(m_root, word, 0);
}

// Name: wordDepth()
// Description: Recursive depth
// Preconditions: Wordtree exists
// Postconditions: Returns the number of edges that leads to the word's node.
int WordTree::wordDepth(Node* node, const string& word, int numEdges){
    if ((!node) || (node->m_word == word)){
        // If we reach a dead end (nullptr) return the number of edges.
        // If the word is found, return the number of edges traveled.
        return numEdges;
    }
    if (word < node->m_word){
        // Recusrse down left subtree
        if (node->m_left){
            return wordDepth(node->m_left, word, numEdges + 1);
        } else {
            return numEdges;
        }
    } else {
        // Recurse down right subtree
        if (node->m_right){
            return wordDepth(node->m_right, word, numEdges + 1);
        } else {
            return numEdges;
        }
    }
}

// Name: leftRotate()
// Description: Sets a Node to be its right child's left child.
// Preconditions: A node and its right child node exist.
// Postconditions: Right child is the new head of the subtree.
Node* WordTree::leftRotate(Node* node){
    if (!node || !node->m_right){
        return node;
    }
    Node* center = node->m_right;
    Node* cLeft = center->m_left;
    center->m_left = node;
    node->m_right = cLeft;
    node = center;
    return center;
}

// Name: rightRotate()
// Description: Sets a Node to be its left child's right child.
// Preconditions: A node and its left child exists.
// Postconditions: Left child becomes the new head of the subtree.
Node* WordTree::rightRotate(Node* node){
    if (!node || !node->m_left){
        return node;
    }
    Node* center = node->m_left;
    Node* cRight = center->m_right;
    center->m_right = node;
    node->m_left = cRight;
    node = center;
    return center;
}

// Name: balanceFactor()
// Description: Checks balance between nodes to check if it needs rotation.
// Preconditions: Node exists
// Postconditions: Balance between nodes is returned.
//                 The absolute value of balance should never be more than 1.
int WordTree::balanceFactor(Node* node) const{
    if (!node){
        // If the node doesn't exist, it doesn't have a balanceFactor
        return 0;
    }
    // Gets the heights of m_left and m_right (-1 if nullptr)
    int leftHeight = -1;
    int rightHeight = -1;
    if (node->m_left){
        leftHeight = node->m_left->m_height;
    }
    if (node->m_right){
        rightHeight = node->m_right->m_height;
    }
    // Returns the difference between the heights
    return (leftHeight - rightHeight);
}

// Name: updateHeight()
// Description: Changes all m_heights to be correct
// Preconditions: Nodes exists
// Postconditions: m_height of all nodes reupdate.
int WordTree::updateHeight(Node* node){
    // Post-Order Traversal
    int leftHeight = -1;
    int rightHeight = -1;
    if (node){
        if (node->m_left) {
            // Left Nodes
            leftHeight = updateHeight(node->m_left);
        }
        if (node->m_right){
            // Right Nodes
            rightHeight = updateHeight(node->m_right);
        }
    }
    // Current Node
    node->m_height = max(leftHeight, rightHeight) + 1;
    return node->m_height;
}

// Name: getTreeHeight()
// Description: Gets the height of the highest node of m_tree (m_root)
// Preconditions: m_root exists
// Postconditions: Returns it's height.
int WordTree::getTreeHeight(){
    // implementation is provided
	// do not modify this function
    return m_root->m_height;
}

// Name: dump()
// Description:
// Preconditions:
// Postconditions:
void WordTree::dump(std::ostream& ostr){
    dump(m_root, ostr);
}

void WordTree::dump(Node* aNode, std::ostream& ostr){
    if (aNode != nullptr){
        ostr << "[";
        dump(aNode->m_left, ostr);//first visit the left child
        ostr << aNode->m_word << ":" << aNode->m_count << ":" << aNode->m_height;//second visit the node itself
        dump(aNode->m_right, ostr);//third visit the right child
        ostr << "]";
    }
}
////////////////////////////////////////////////////////////
// Name: BNode()
// Description: BNodes server as nodes for the BookTree splay Tree
// Preconditions: None
// Postconditions: An empty BNode is created
BNode::BNode(){
    m_title = "";
    m_author = "";
    m_tree = WordTree();
    m_left = nullptr;
    m_right = nullptr;
}

// Name: BNode()
// Description: BNodes serve as nodes for the BookTree splay tree.
// Preconditions: None
// Postconditions: A BNode is created.
BNode::BNode(string title, string author, string text){
    m_title = title;
    m_author = author;
    m_left = nullptr;
    m_right = nullptr;
    m_tree = WordTree();
    int textLength = text.length();
    string m_word = "";
    // 1. Treat the text as an array.
    // 2. Run a for loop until the end of text.size
    // 3. Copy a character until there's a complete word, then insert that word 
    //    into the AVL tree.
    // 4. Parse the text and insert it into the Node.
    // Consider that:
    //      1 - The delimiter marks when the word is complete.
    //      2 - Use an if statement that checks for the delimiter. 
    //          If so, end the word, and insert it.
    for (int i = 0; i < textLength; i++){
        if (text[i] != ' '){
	        m_word += text[i];
        } else {
    	    m_tree.insert(m_word);
	        m_word = "";
        }
    }
}

// Name: ~BNode()
// Description: Destructor for BNode. Not needed for this program.
// Preconditions: Code has finished
// Postconditions: BNode data is deallocated.
BNode::~BNode(){
    // No need to deallocate data; clears all variables.
    m_title = "";
    m_author = "";
    m_left = nullptr;
    m_right = nullptr;
    // m_tree takes care of itself.
}

// Name: findFrequency()
// Description:
// Preconditions:
// Postconditions:
int BNode::findFrequency(string word){
    Node* theWord = m_tree.find(word);
    if (theWord){
        return theWord->getFrequency();
    } else {
        return 0;
    }
}

// Name: searchCount()
// Description: Gets searchCount from m_tree
// Preconditions: BNode's m_tree exists
// Postconditions: Returns searchCount
int BNode::searchCount(string word){
    return m_tree.searchCount(word);
}

// Name: getTextTreeHeight()
// Description: Gets treeHeight from m_tree
// Preconditions: BNode's m_tree exists
// Postconditions: Returns the tree height
int BNode::getTextTreeHeight(){
    return m_tree.getTreeHeight();
}


