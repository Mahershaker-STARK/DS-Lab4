#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int data) {
        this->data = data;
        left = NULL;
        right = NULL;
    }
};

class QueueNode {
public:
    Node* treeNode;
    QueueNode* next;

    QueueNode(Node* treeNode) {
        this->treeNode = treeNode;
        next = NULL;
    }
};

class Queue {
    QueueNode* front;
    QueueNode* rear;
    int count;

public:
    Queue() {
        front = NULL;
        rear = NULL;
        count = 0;
    }

    ~Queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    bool isEmpty() {
        return front == NULL;
    }

    int getSize() {
        return count;
    }

    void enqueue(Node* treeNode) {
        QueueNode* newNode = new QueueNode(treeNode);
        if (rear == NULL) {
            front = newNode;
        } else {
            rear->next = newNode;
        }
        rear = newNode;
        count++;
    }

    Node* dequeue() {
        if (front == NULL) {
            return NULL;
        }
        QueueNode* temp = front;
        Node* treeNode = temp->treeNode;
        front = front->next;
        if (front == NULL) {
            rear = NULL;
        }
        delete temp;
        count--;
        return treeNode;
    }
};

class Tree {
    Node* root;

    int getDepth(Node* node) {
        if (node == NULL) {
            return 0;
        }
        int leftDepth = getDepth(node->left);
        int rightDepth = getDepth(node->right);
        if (leftDepth > rightDepth) {
            return leftDepth + 1;
        }
        return rightDepth + 1;
    }

    void displayInorder(Node* node) {
        if (node == NULL) {
            return;
        }
        displayInorder(node->left);
        cout << node->data << "  ";
        displayInorder(node->right);
    }

    void deleteTree(Node* node) {
        if (node == NULL) {
            return;
        }
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    Tree() {
        root = NULL;
    }

    ~Tree() {
        deleteTree(root);
    }

    void add(int data) {
        Node* newNode = new Node(data);
        if (root == NULL) {
            root = newNode;
            return;
        }
        Node* current = root;
        Node* parent = NULL;
        while (current != NULL) {
            parent = current;
            if (data > current->data) {
                current = current->right;
            } else {
                current = current->left;
            }
        }
        if (data > parent->data) {
            parent->right = newNode;
        } else {
            parent->left = newNode;
        }
    }

    int getMaxDepth() {
        return getDepth(root);
    }

    int getMaxDepthBFS() {
        if (root == NULL) {
            return 0;
        }
        Queue q;
        q.enqueue(root);
        int depth = 0;
        while (!q.isEmpty()) {
            int levelSize = q.getSize();
            for (int i = 0; i < levelSize; i++) {
                Node* current = q.dequeue();
                if (current->left != NULL) {
                    q.enqueue(current->left);
                }
                if (current->right != NULL) {
                    q.enqueue(current->right);
                }
            }
            depth++;
        }
        return depth;
    }

    void traverse() {
        cout << "=====================================================" << endl;
        displayInorder(root);
        cout << endl << "=====================================================" << endl;
    }
};

int main() {
    Tree empty;
    cout << "Empty tree" << endl;
    cout << "Recursive (DFS) depth : " << empty.getMaxDepth() << endl;
    cout << "Iterative (BFS) depth : " << empty.getMaxDepthBFS() << endl;

    Tree t;
    int values[] = {45, 20, 60, 10, 30, 55, 70, 25, 35, 33};
    int n = sizeof(values) / sizeof(values[0]);
    for (int i = 0; i < n; i++) {
        t.add(values[i]);
    }

    t.traverse();
    cout << "Recursive (DFS) depth : " << t.getMaxDepth() << endl;
    cout << "Iterative (BFS) depth : " << t.getMaxDepthBFS() << endl;

    Tree line;
    for (int i = 1; i <= 6; i++) {
        line.add(i * 10);
    }
    cout << "Tree with one node per level" << endl;
    cout << "Recursive (DFS) depth : " << line.getMaxDepth() << endl;
    cout << "Iterative (BFS) depth : " << line.getMaxDepthBFS() << endl;

    cout << "Ay 5edma <3 " << endl;
    return 0;
}
