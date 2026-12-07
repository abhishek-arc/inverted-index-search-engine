#include "AVLTree.h"
#include "PageEntry.h"

AVLTree::AVLTree() : root(nullptr), count(0) {}

AVLTree::~AVLTree() { destroy(root); }

void AVLTree::destroy(Node* node) {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

int AVLTree::heightOf(const Node* n) { return n == nullptr ? 0 : n->height; }

int AVLTree::balanceOf(const Node* n) {
    return n == nullptr ? 0 : heightOf(n->left) - heightOf(n->right);
}

void AVLTree::updateHeight(Node* n) {
    int hl = heightOf(n->left);
    int hr = heightOf(n->right);
    n->height = 1 + (hl > hr ? hl : hr);
}

AVLTree::Node* AVLTree::rotateRight(Node* y) {
    Node* x = y->left;
    Node* t2 = x->right;
    x->right = y;
    y->left = t2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

AVLTree::Node* AVLTree::rotateLeft(Node* x) {
    Node* y = x->right;
    Node* t2 = y->left;
    y->left = x;
    x->right = t2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

AVLTree::Node* AVLTree::rebalance(Node* n) {
    updateHeight(n);
    int balance = balanceOf(n);
    if (balance > 1) {                       // left heavy
        if (balanceOf(n->left) < 0) {        // left-right case
            n->left = rotateLeft(n->left);
        }
        return rotateRight(n);               // left-left case
    }
    if (balance < -1) {                      // right heavy
        if (balanceOf(n->right) > 0) {       // right-left case
            n->right = rotateRight(n->right);
        }
        return rotateLeft(n);                // right-right case
    }
    return n;
}

int AVLTree::compare(const Position& a, const Position& b) {
    if (a.getWordIndex() != b.getWordIndex()) {
        return a.getWordIndex() < b.getWordIndex() ? -1 : 1;
    }
    int ida = a.getPageEntry() ? a.getPageEntry()->getId() : -1;
    int idb = b.getPageEntry() ? b.getPageEntry()->getId() : -1;
    if (ida != idb) return ida < idb ? -1 : 1;
    return 0;
}

AVLTree::Node* AVLTree::insert(Node* node, const Position& p, bool& inserted) {
    if (node == nullptr) {
        inserted = true;
        return new Node(p);
    }
    int c = compare(p, node->data);
    if (c < 0) {
        node->left = insert(node->left, p, inserted);
    } else if (c > 0) {
        node->right = insert(node->right, p, inserted);
    } else {
        inserted = false;                    // duplicate, nothing to do
        return node;
    }
    return rebalance(node);
}

bool AVLTree::insert(const Position& p) {
    bool inserted = false;
    root = insert(root, p, inserted);
    if (inserted) ++count;
    return inserted;
}

const Position* AVLTree::findByTermIndex(int termIndex) const {
    const Node* cur = root;
    while (cur != nullptr) {
        int t = cur->data.getTermIndex();
        if (termIndex == t) return &cur->data;
        cur = (termIndex < t) ? cur->left : cur->right;
    }
    return nullptr;
}

void AVLTree::inOrder(const Node* node, MyLinkedList<Position>& out) {
    if (node == nullptr) return;
    inOrder(node->left, out);
    out.addLast(node->data);
    inOrder(node->right, out);
}

void AVLTree::inOrder(MyLinkedList<Position>& out) const { inOrder(root, out); }

bool AVLTree::isBalanced(const Node* node) {
    if (node == nullptr) return true;
    int bal = balanceOf(node);
    if (bal < -1 || bal > 1) return false;
    return isBalanced(node->left) && isBalanced(node->right);
}

bool AVLTree::isBalanced() const { return isBalanced(root); }

bool AVLTree::isValidBST(const Node* node, const Position* minPos, const Position* maxPos) {
    if (node == nullptr) return true;
    if (minPos != nullptr && compare(node->data, *minPos) <= 0) return false;
    if (maxPos != nullptr && compare(node->data, *maxPos) >= 0) return false;
    return isValidBST(node->left, minPos, &node->data) &&
           isValidBST(node->right, &node->data, maxPos);
}

bool AVLTree::isValidBST() const { return isValidBST(root, nullptr, nullptr); }
