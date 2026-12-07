#ifndef AVL_TREE_H
#define AVL_TREE_H

#include "MyLinkedList.h"
#include "Position.h"

// Height-balanced BST of Position entries.
// Nodes are ordered by word index (ties broken by page id, so one tree can also
// hold positions from several pages, as in the inverted index).
class AVLTree {
private:
    struct Node {
        Position data;
        Node* left;
        Node* right;
        int height;
        explicit Node(const Position& p) : data(p), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root;
    int count;

    static int heightOf(const Node* n);
    static int balanceOf(const Node* n);
    static void updateHeight(Node* n);
    static Node* rotateRight(Node* y);
    static Node* rotateLeft(Node* x);
    static Node* rebalance(Node* n);
    static int compare(const Position& a, const Position& b);
    static Node* insert(Node* node, const Position& p, bool& inserted);
    static void inOrder(const Node* node, MyLinkedList<Position>& out);
    static void destroy(Node* node);
    static bool isBalanced(const Node* node);
    static bool isValidBST(const Node* node, const Position* minPos, const Position* maxPos);

public:
    AVLTree();
    ~AVLTree();
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    // Inserts p; returns false if an equal position already exists.
    bool insert(const Position& p);

    // Finds the position whose termIndex equals the given value in O(log n).
    // Valid for trees whose positions all belong to one page (termIndex grows
    // monotonically with wordIndex inside a page). Returns nullptr if absent.
    const Position* findByTermIndex(int termIndex) const;

    // Appends all positions in increasing word-index order.
    void inOrder(MyLinkedList<Position>& out) const;

    int size() const { return count; }
    int height() const { return heightOf(root); }
    bool isBalanced() const;
    bool isValidBST() const;
};

#endif
