#include <iostream>
#include <algorithm>
#include <cassert>

class MeldableHeap {
private:
    struct Node {
        int value;
        int height;
        Node* left;
        Node* right;
    };

    Node* root = nullptr;

    int height(Node* node);
    Node* meld(Node* h1, Node* h2);

public:
    bool is_empty();
    int get_min();

    void insert(int val);
    int remove_min();
    void merge(MeldableHeap& other);
};

bool MeldableHeap::is_empty(){
    if(root == nullptr){
        return true;
    }
    return false;
}

int MeldableHeap::get_min(){
    return root->value;
}

int MeldableHeap::height(Node* node){
    if(node != nullptr){
        return node->height;
    }
    return -1;
}


MeldableHeap::Node* MeldableHeap::meld(Node* h1, Node* h2){

    if (h1 == nullptr) {
    return h2;
    }

    if (h2 == nullptr) {
        return h1;
    }

    if (h1->value > h2->value) {
        std::swap(h1, h2);
    }

    if(height(h1->left) < height(h1->right)) {
        h1->left = meld(h1->left, h2);
    } else{
        h1->right = meld(h1->right, h2);
    }

    // uppdatera height:
    h1->height = 1 + std::max(height(h1->left), height(h1->right));

    return h1;
}

void MeldableHeap::insert(int val){
    Node* newNode = new Node{val, 0, nullptr, nullptr};
    root = meld(root, newNode);
}

int MeldableHeap::remove_min(){
    int val = root->value;

    Node* oldroot = root;
    root = meld(root->right, root->left);

    delete oldroot;

    return val;
}

void MeldableHeap::merge(MeldableHeap &other){
    root = meld(root, other.root);

    other.root = nullptr;
}

int main() {
    MeldableHeap h1;
    MeldableHeap h2;

    assert(h1.is_empty());

    h1.insert(8);
    h1.insert(2);
    h1.insert(10);

    h2.insert(5);
    h2.insert(1);
    h2.insert(7);

    assert(h1.get_min() == 2);
    assert(h2.get_min() == 1);

    h1.merge(h2);

    assert(h2.is_empty());
    assert(h1.get_min() == 1);

    assert(h1.remove_min() == 1);
    assert(h1.remove_min() == 2);
    assert(h1.remove_min() == 5);
    assert(h1.remove_min() == 7);
    assert(h1.remove_min() == 8);
    assert(h1.remove_min() == 10);

    assert(h1.is_empty());

    std::cout << "All tests passed!\n";

    return 0;
}



/*
 * Meldable Min Heap
 *
 * Properties:
 *   - Every parent is smaller than or equal to its children.
 *   - The minimum element is stored at the root.
 *   - The tree does not need to be complete.
 *   - Each node stores its subtree height.
 *
 * Operations:
 *   meld():       Combines two heaps recursively.
 *   insert():     Melds the heap with a new single-node heap.
 *   remove_min(): Removes the root and melds its two subtrees.
 *   merge():      Melds two existing heaps.
 *
 * Time complexity (assuming logarithmic tree heights):
 *   is_empty()    O(1)
 *   get_min()     O(1)
 *   height()      O(1)
 *   meld()        O(log(n + m))
 *   insert()      O(log n)
 *   remove_min()  O(log n)
 *   merge()       O(log(n + m))
 *
 * Space complexity:
 *   Storage:          O(n)
 *   Recursive meld:   O(h1 + h2) auxiliary space
 *
 * n, m   = number of nodes in the heaps
 * h1, h2 = heights of the two heaps
 */