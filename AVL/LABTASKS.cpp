#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

int maximum(int a, int b) {
    if (a > b)
        return a;
    else
        return b;
}

int height(Node* root) {
    if (root == nullptr)
        return 0;

    return root->height;
}

int balanceFactor(Node* root) {
    if (root == nullptr)
        return 0;

    return height(root->left) - height(root->right);
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    y->height = 1 + maximum(height(y->left),
                            height(y->right));

    x->height = 1 + maximum(height(x->left),
                            height(x->right));

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    x->height = 1 + maximum(height(x->left),
                            height(x->right));

    y->height = 1 + maximum(height(y->left),
                            height(y->right));

    return y;
}

//lab task 1
Node* insert(Node* root, int value) {

    if (root == nullptr)
        return new Node(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    else
        return root;

    // Update height
    root->height = 1 + maximum(height(root->left),
                               height(root->right));

    int balance = balanceFactor(root);

    // LL Case
    if (balance > 1 && value < root->left->data)
        return rightRotate(root);

    // RR Case
    if (balance < -1 && value > root->right->data)
        return leftRotate(root);

    // LR Case
    if (balance > 1 && value > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if (balance < -1 && value < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* minValueNode(Node* root) {

    while (root->left != nullptr) {
        root = root->left;
    }

    return root;
}

Node* deleteNode(Node* root, int value) {

    if (root == nullptr)
        return root;

    if (value < root->data)
        root->left = deleteNode(root->left, value);

    else if (value > root->data)
        root->right = deleteNode(root->right, value);

    else {

        // No left child
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        // No right child
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Two children
        else {
            Node* temp = minValueNode(root->right);

            root->data = temp->data;

            root->right = deleteNode(root->right,
                                     temp->data);
        }
    }

    // Update height
    root->height = 1 + maximum(height(root->left),
                               height(root->right));

    int balance = balanceFactor(root);

    // LL Case
    if (balance > 1 && balanceFactor(root->left) >= 0)
        return rightRotate(root);

    // RR Case
    if (balance < -1 && balanceFactor(root->right) <= 0)
        return leftRotate(root);

    // LR Case
    if (balance > 1 && balanceFactor(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if (balance < -1 && balanceFactor(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

bool search(Node* root, int value) {

    if (root == nullptr)
        return false;

    if (root->data == value)
        return true;

    if (value < root->data)
        return search(root->left, value);

    else
        return search(root->right, value);
}

void inorder(Node* root) {

    if (root == nullptr)
        return;

    inorder(root->left);

    cout << root->data << " ";

    inorder(root->right);
}

//lab task 2
void levelOrder(Node* root) {

    if (root == nullptr)
        return;

    Node* queue[100];

    int front = 0;
    int rear = 0;

    queue[rear] = root;
    rear++;

    while (front < rear) {

        Node* current = queue[front];
        front++;

        cout << current->data << " ";

        if (current->left != nullptr) {
            queue[rear] = current->left;
            rear++;
        }

        if (current->right != nullptr) {
            queue[rear] = current->right;
            rear++;
        }
    }
}

int main() {

    Node* root = nullptr;

    int arr[] = {10, 20, 30, 40, 50, 25};
    int n = 6;

    for (int i = 0; i < n; i++) {
        root = insert(root, arr[i]);
    }

    cout << "Inorder Traversal: ";
    inorder(root);

    cout << "\nLevel Order Traversal: ";
    levelOrder(root);

    root = deleteNode(root, 30);

    cout << "\nInorder After Deletion: ";
    inorder(root);

    cout << "\nLevel Order After Deletion: ";
    levelOrder(root);

    cout << "\nSearching 25: ";

    if (search(root, 25))
        cout << "Found";
    else
        cout << "Not Found";

    return 0;
}