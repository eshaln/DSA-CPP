#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;
    Node(int val) {
        data = val;
        left = NULL;
        right = NULL;
    }

    Node* insert(Node* root, int data) {
        if (root == NULL) {
            Node* newNode = new Node(data);
            newNode->left = NULL;
            newNode->right = NULL;
            root = newNode;
            return root;

        }
        if (data < root->data)
        {
            root->left = insert(root->left, data);
        }
        else if (data > root->data){
            root->right = insert(root->right, data);


        }
        return root;

    }

};
int main() {
    Node* root = NULL;

    root = root->insert(root, 10);
    root = root->insert(root, 5);
    root = root->insert(root, 15);
    root = root->insert(root, 3);
    root = root->insert(root, 7);
}