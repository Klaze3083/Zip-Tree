#include <bits/stdc++.h>
using namespace std;

// ─────────────────────────────────────────────
//  Rank Generation
//  Geometric distribution: P(rank = k) = (1/2)^(k+1)
//  Expected rank = 1, Expected tree height = O(log n)
// ─────────────────────────────────────────────

int randomRank() {
    int rank = 0;
    while (rand() % 2 == 0) rank++;
    return rank;
}

// ─────────────────────────────────────────────
//  Node Structure
// ─────────────────────────────────────────────

struct Node {
    int key;
    int rank;
    Node* left;
    Node* right;

    Node(int k) {
        key   = k;
        rank  = randomRank();
        left  = nullptr;
        right = nullptr;
    }
};

// ─────────────────────────────────────────────
//  Zip Tree Class
// ─────────────────────────────────────────────

class ZipTree {
private:
    Node* root;

    // ── UNZIP ──────────────────────────────────
    // Splits the subtree rooted at 'node' into two BSTs:
    //   left  → all keys < x
    //   right → all keys >= x
    // Used during INSERT to make room for the new node.

    void unzip(Node* node, int x, Node*& left, Node*& right) {
        if (node == nullptr) {
            left  = nullptr;
            right = nullptr;
            return;
        }

        if (node->key < x) {
            // node goes into left part; recurse on right subtree
            left       = node;
            unzip(node->right, x, node->right, right);
        } else {
            // node goes into right part; recurse on left subtree
            right     = node;
            unzip(node->left, x, left, node->left);
        }
    }

    // ── ZIP ────────────────────────────────────
    // Merges two BSTs (left has keys < right) into one
    // by always choosing the root with the higher rank.
    // Used during DELETE to rejoin the two subtrees.

    Node* zip(Node* left, Node* right) {
        // base cases
        if (left  == nullptr) return right;
        if (right == nullptr) return left;

        if (left->rank >= right->rank) {
            // left root wins — attach merged result on its right
            left->right = zip(left->right, right);
            return left;
        } else {
            // right root wins — attach merged result on its left
            right->left = zip(left, right->left);
            return right;
        }
    }

    // ── INSERT HELPER ──────────────────────────
    // Inserts 'newNode' into the subtree rooted at 'node'.
    // If newNode's rank is high enough it becomes the new root
    // of the subtree (via unzip), otherwise it descends normally.

    Node* insertHelper(Node* node, Node* newNode) {
        if (node == nullptr) return newNode;

        if (newNode->rank > node->rank) {
            // newNode outranks current root → split here
            unzip(node, newNode->key, newNode->left, newNode->right);
            return newNode;
        }

        // newNode's rank is not high enough → go deeper
        if (newNode->key < node->key) {
            node->left  = insertHelper(node->left,  newNode);
        } else {
            node->right = insertHelper(node->right, newNode);
        }
        return node;
    }

    // ── DELETE HELPER ──────────────────────────
    // Removes the node with key 'x' from the subtree rooted at 'node'.
    // When found, its two children are zipped together to fill the gap.

    Node* deleteHelper(Node* node, int x) {
        if (node == nullptr) return nullptr; // key not found

        if (x == node->key) {
            // found the node — zip its children and discard it
            Node* merged = zip(node->left, node->right);
            delete node;
            return merged;
        }

        if (x < node->key) {
            node->left  = deleteHelper(node->left,  x);
        } else {
            node->right = deleteHelper(node->right, x);
        }
        return node;
    }

    // ── SEARCH HELPER ──────────────────────────
    // Standard BST search — rank does not affect search path.

    Node* searchHelper(Node* node, int x) {
        if (node == nullptr)  return nullptr;
        if (node->key == x)   return node;

        if (x < node->key)
            return searchHelper(node->left,  x);
        else
            return searchHelper(node->right, x);
    }

    // ── INORDER HELPER ─────────────────────────
    void inorderHelper(Node* node) {
        if (node == nullptr) return;
        inorderHelper(node->left);
        cout << node->key << "(r=" << node->rank << ") ";
        inorderHelper(node->right);
    }

    // ── HEIGHT HELPER ──────────────────────────
    int heightHelper(Node* node) {
        if (node == nullptr) return 0;
        return 1 + max(heightHelper(node->left), heightHelper(node->right));
    }

    // ── FREE TREE ──────────────────────────────
    void freeTree(Node* node) {
        if (node == nullptr) return;
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }

public:
    ZipTree() : root(nullptr) {}
    ~ZipTree() { freeTree(root); }

    // ── INSERT ─────────────────────────────────
    void insert(int key) {
        Node* newNode = new Node(key);
        root = insertHelper(root, newNode);
    }

    // ── DELETE ─────────────────────────────────
    void remove(int key) {
        root = deleteHelper(root, key);
    }

    // ── SEARCH ─────────────────────────────────
    bool search(int key) {
        return searchHelper(root, key) != nullptr;
    }

    // ── INORDER TRAVERSAL ──────────────────────
    // Should print keys in sorted order if the BST property holds.
    void inorder() {
        inorderHelper(root);
        cout << endl;
    }

    // ── TREE HEIGHT ────────────────────────────
    int height() {
        return heightHelper(root);
    }
};

// ─────────────────────────────────────────────
//  Main — basic demo
// ─────────────────────────────────────────────

int main() {
    srand(42); // fixed seed for reproducibility

    ZipTree zt;

    // Insert some values
    int values[] = {10, 20, 5, 15, 8, 25, 3, 7};
    for (int v : values) zt.insert(v);

    cout << "Inorder after insertions:" << endl;
    zt.inorder();

    cout << "Tree height: " << zt.height() << endl;

    // Search
    cout << "\nSearch 15: " << (zt.search(15) ? "Found" : "Not found") << endl;
    cout << "Search 99: " << (zt.search(99) ? "Found" : "Not found") << endl;

    // Delete
    zt.remove(10);
    zt.remove(5);
    cout << "\nInorder after deleting 10 and 5:" << endl;
    zt.inorder();

    cout << "Tree height after deletion: " << zt.height() << endl;

    return 0;
}
