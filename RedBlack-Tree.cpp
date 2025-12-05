#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>

class Node {
public:
    int key;
    char color;
    Node* left;
    Node* right;
    Node* parent;

    Node(int k) : key(k), color('R'), left(nullptr), right(nullptr), parent(nullptr) {}
};

class RedBlackTree {
public:
    Node* root;

    RedBlackTree() : root(nullptr) {}
    void printTree(const Node* node) const;
    void leftRotate(Node*& root, Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nullptr)
            y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node*& root, Node* y) {
        Node* x = y->left;
        y->left = x->right;
        if (x->right != nullptr)
            x->right->parent = y;
        x->parent = y->parent;
        if (y->parent == nullptr)
            root = x;
        else if (y == y->parent->right)
            y->parent->right = x;
        else
            y->parent->left = x;
        x->right = y;
        y->parent = x;
    }

    void insertFix(Node*& root, Node* k) {
        while (k->parent->color == 'R') {
            if (k->parent == k->parent->parent->right) {
                Node* u = k->parent->parent->left;
                if (u->color == 'R') {
                    u->color = 'B';
                    k->parent->color = 'B';
                    k->parent->parent->color = 'R';
                    k = k->parent->parent;
                }
                else {
                    if (k == k->parent->left) {
                        k = k->parent;
                        rightRotate(root, k);
                    }
                    k->parent->color = 'B';
                    k->parent->parent->color = 'R';
                    leftRotate(root, k->parent->parent);
                }
            }
            else {
                Node* u = k->parent->parent->right;
                if (u->color == 'R') {
                    u->color = 'B';
                    k->parent->color = 'B';
                    k->parent->parent->color = 'R';
                    k = k->parent->parent;
                }
                else {
                    if (k == k->parent->right) {
                        k = k->parent;
                        leftRotate(root, k);
                    }
                    k->parent->color = 'B';
                    k->parent->parent->color = 'R';
                    rightRotate(root, k->parent->parent);
                }
            }
        }
        root->color = 'B';
    }

    void insert(int key) {
        Node* node = new Node(key);
        Node* parent = nullptr;
        Node* current = root;

        while (current != nullptr) {
            parent = current;
            if (key < current->key)
                current = current->left;
            else
                current = current->right;
        }

        node->parent = parent;

        if (parent == nullptr)
            root = node;
        else if (key < parent->key)
            parent->left = node;
        else
            parent->right = node;

        node->color = 'R';
        node->left = nullptr;
        node->right = nullptr;

        insertFix(root, node);
    }

    void levelOrder() {
        std::vector<Node*> queue;
        Node* current = root;
        queue.push_back(current);

        while (!queue.empty()) {
            current = queue.front();
            queue.erase(queue.begin());

            if (current->left != nullptr)
                queue.push_back(current->left);
            if (current->right != nullptr)
                queue.push_back(current->right);

            std::cout << current->key << " ";
        }
        std::cout << std::endl;
    }

    
};
void RedBlackTree::printTree() const {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Red-Black Tree");

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear();

        printTree(root);

        window.display();
    }
}

int main() {
    RedBlackTree tree;
    tree.insert(50);
    tree.insert(30);
    tree.insert(20);
    tree.insert(40);
    tree.insert(70);
    tree.insert(60);
    tree.insert(80);

    std::cout << "Level Order Traversal: ";
    tree.levelOrder();

    tree.printTree();

    return 0;
};
