#include <iostream>
using namespace std;

// ==========================================
// 1. NODE STRUCTURE
// ==========================================

struct node
{
    int data;
    int ht;

    node *left;
    node *right;
};

// ==========================================
// 2. HEIGHT FUNCTION
// ==========================================

int height(node *T)
{
    if (T == NULL)
        return 0;

    return T->ht;
}

// ==========================================
// 3. BALANCE FACTOR
// ==========================================

int BF(node *T)
{
    if (T == NULL)
        return 0;

    return height(T->left) - height(T->right);
}

// ==========================================
// 4. UPDATE HEIGHT
// ==========================================

void updateHeight(node *T)
{
    if (T == NULL)
        return;

    int leftHeight = height(T->left);
    int rightHeight = height(T->right);

    if (leftHeight > rightHeight)
        T->ht = leftHeight + 1;
    else
        T->ht = rightHeight + 1;
}

// ==========================================
// 5. RIGHT ROTATION
// ==========================================

node* rotateRight(node *T)
{
    node *newRoot = T->left;

    // Subtree that needs to be transferred
    node *transferSubtree = newRoot->right;

    // Perform rotation
    newRoot->right = T;
    T->left = transferSubtree;

    // Update heights
    updateHeight(T);
    updateHeight(newRoot);

    return newRoot;
}

// ==========================================
// 6. LEFT ROTATION
// ==========================================

node* rotateLeft(node *T)
{
    node *newRoot = T->right;

    // Subtree that needs to be transferred
    node *transferSubtree = newRoot->left;

    // Perform rotation
    newRoot->left = T;
    T->right = transferSubtree;

    // Update heights
    updateHeight(T);
    updateHeight(newRoot);

    return newRoot;
}

// ==========================================
// 7. BALANCE FUNCTION
// ==========================================

node* balance(node *T)
{
    int bf = BF(T);

    // Left-heavy tree
    if (bf > 1)
    {
        // LR case
        if (BF(T->left) < 0)
        {
            T->left = rotateLeft(T->left);
        }

        // LL case, or second step of LR
        return rotateRight(T);
    }

    // Right-heavy tree
    if (bf < -1)
    {
        // RL case
        if (BF(T->right) > 0)
        {
            T->right = rotateRight(T->right);
        }

        // RR case, or second step of RL
        return rotateLeft(T);
    }

    return T;
}

// ==========================================
// 8. INSERT FUNCTION
// ==========================================

node* insert(node *T, int value)
{
    // Normal BST insertion
    if (T == NULL)
    {
        node *newNode = new node;

        newNode->data = value;
        newNode->ht = 1;

        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if (value < T->data)
    {
        T->left = insert(T->left, value);
    }
    else if (value > T->data)
    {
        T->right = insert(T->right, value);
    }
    else
    {
        // Duplicate product ID
        cout << "Product ID already exists: " << value << endl;
        return T;
    }

    // Update height after insertion
    updateHeight(T);

    // Automatically detect and resolve imbalance
    T = balance(T);

    return T;
}

// ==========================================
// 9. INORDER TRAVERSAL
// ==========================================

void inorder(node *T)
{
    if (T == NULL)
        return;

    inorder(T->left);

    cout << T->data << " ";

    inorder(T->right);
}

// ==========================================
// 10. PREORDER TRAVERSAL
// ==========================================

void preorder(node *T)
{
    if (T == NULL)
        return;

    cout << T->data << " ";

    preorder(T->left);
    preorder(T->right);
}

// ==========================================
// 11. POSTORDER TRAVERSAL
// ==========================================

void postorder(node *T)
{
    if (T == NULL)
        return;

    postorder(T->left);
    postorder(T->right);

    cout << T->data << " ";
}

// ==========================================
// 12. DISPLAY TREE WITH HEIGHT AND BF
// ==========================================

void displayBF(node *T)
{
    if (T == NULL)
        return;

    displayBF(T->left);

    cout << "Product ID: " << T->data
         << " | Height: " << T->ht
         << " | BF: " << BF(T) << endl;

    displayBF(T->right);
}

// ==========================================
// 13. DISPLAY TREE SIDEWAYS
// ==========================================

void displayTree(node *T, int space)
{
    if (T == NULL)
        return;

    space += 5;

    displayTree(T->right, space);

    cout << endl;

    for (int i = 5; i < space; i++)
        cout << " ";

    cout << T->data << endl;

    displayTree(T->left, space);
}

// ==========================================
// 14. MAIN FUNCTION
// ==========================================

int main()
{
    node *root = NULL;

    // Create the given initial AVL tree.
    // This insertion order preserves its exact shape.

    root = insert(root, 500);
    root = insert(root, 200);
    root = insert(root, 700);
    root = insert(root, 100);
    root = insert(root, 400);

    cout << "========== INITIAL AVL TREE ==========" << endl;

    displayTree(root, 0);

    cout << "\nInitial Balance Factors:" << endl;
    displayBF(root);

    // Insert the new product
    cout << "\n========== INSERTING PRODUCT 350 ==========" << endl;

    root = insert(root, 350);

    cout << "\n========== FINAL AVL TREE ==========" << endl;

    displayTree(root, 0);

    cout << "\nFinal Balance Factors:" << endl;
    displayBF(root);

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << "\nPreorder Traversal: ";
    preorder(root);

    cout << "\nPostorder Traversal: ";
    postorder(root);

    cout << endl;

    return 0;
}