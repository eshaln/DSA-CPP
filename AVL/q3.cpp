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
// 3. BALANCE FACTOR FUNCTION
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
// 5. LEFT ROTATION
// ==========================================

node* rotateLeft(node *T)
{
    node *newRoot = T->right;

    // Transfer subtree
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
// 6. RIGHT ROTATION
// ==========================================

node* rotateRight(node *T)
{
    node *newRoot = T->left;

    // Transfer subtree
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
// 7. BALANCE FUNCTION
// ==========================================

node* balance(node *T)
{
    if (T == NULL)
        return T;

    int bf = BF(T);

    // Left-heavy tree
    if (bf > 1)
    {
        // LR case
        if (BF(T->left) < 0)
        {
            cout << "LR rotation at node "
                 << T->data << endl;

            T->left = rotateLeft(T->left);
        }
        else
        {
            cout << "LL rotation at node "
                 << T->data << endl;
        }

        return rotateRight(T);
    }

    // Right-heavy tree
    if (bf < -1)
    {
        // RL case
        if (BF(T->right) > 0)
        {
            cout << "RL rotation at node "
                 << T->data << endl;

            T->right = rotateRight(T->right);
        }
        else
        {
            cout << "RR rotation at node "
                 << T->data << endl;
        }

        return rotateLeft(T);
    }

    return T;
}

// ==========================================
// 8. INSERT FUNCTION
// ==========================================

node* insert(node *T, int value)
{
    if (T == NULL)
    {
        node *newNode = new node;

        newNode->data = value;
        newNode->ht = 1;

        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    // BST insertion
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
        cout << "Duplicate flight number: "
             << value << endl;

        return T;
    }

    // Update height
    updateHeight(T);

    // Restore AVL balance
    T = balance(T);

    return T;
}

// ==========================================
// 9. FIND MINIMUM NODE
// ==========================================

node* findMin(node *T)
{
    while (T->left != NULL)
    {
        T = T->left;
    }

    return T;
}

// ==========================================
// 10. DELETE FUNCTION
// ==========================================

node* deleteNode(node *T, int value)
{
    if (T == NULL)
    {
        cout << "Flight number not found: "
             << value << endl;

        return NULL;
    }

    // Search for the node
    if (value < T->data)
    {
        T->left = deleteNode(T->left, value);
    }
    else if (value > T->data)
    {
        T->right = deleteNode(T->right, value);
    }
    else
    {
        // Case 1: No child
        if (T->left == NULL && T->right == NULL)
        {
            delete T;
            return NULL;
        }

        // Case 2: Only right child
        else if (T->left == NULL)
        {
            node *temp = T->right;

            delete T;

            return temp;
        }

        // Case 2: Only left child
        else if (T->right == NULL)
        {
            node *temp = T->left;

            delete T;

            return temp;
        }

        // Case 3: Two children
        else
        {
            node *temp = findMin(T->right);

            // Copy inorder successor's value
            T->data = temp->data;

            // Delete the successor
            T->right = deleteNode(T->right, temp->data);
        }
    }

    // Update height after deletion
    updateHeight(T);

    // Restore AVL balance
    T = balance(T);

    return T;
}

// ==========================================
// 11. INORDER TRAVERSAL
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
// 12. PREORDER TRAVERSAL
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
// 13. POSTORDER TRAVERSAL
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
// 14. DISPLAY TREE SIDEWAYS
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
// 15. DISPLAY HEIGHT AND BF
// ==========================================

void displayBF(node *T)
{
    if (T == NULL)
        return;

    displayBF(T->left);

    cout << "Flight: " << T->data
         << " | Height: " << T->ht
         << " | BF: " << BF(T) << endl;

    displayBF(T->right);
}

// ==========================================
// 16. FREE TREE MEMORY
// ==========================================

void destroyTree(node *T)
{
    if (T == NULL)
        return;

    destroyTree(T->left);
    destroyTree(T->right);

    delete T;
}

// ==========================================
// 17. MAIN FUNCTION
// ==========================================

int main()
{
    node *root = NULL;

    // Create the given initial AVL tree
    root = insert(root, 40);
    root = insert(root, 20);
    root = insert(root, 70);
    root = insert(root, 60);
    root = insert(root, 80);

    cout << "\n========== INITIAL AVL TREE ==========\n";

    displayTree(root, 0);

    cout << "\nInitial Balance Factors:\n";
    displayBF(root);

    // ======================================
    // DELETE FLIGHT 20
    // ======================================

    cout << "\n========== CANCELLING FLIGHT 20 ==========\n";

    root = deleteNode(root, 20);

    cout << "\nTree After Deletion and Rebalancing:\n";
    displayTree(root, 0);

    cout << "\nBalance Factors After Deletion:\n";
    displayBF(root);

    // ======================================
    // INSERT FLIGHT 65
    // ======================================

    cout << "\n========== SCHEDULING FLIGHT 65 ==========\n";

    root = insert(root, 65);

    cout << "\nFinal AVL Tree:\n";
    displayTree(root, 0);

    cout << "\nFinal Balance Factors:\n";
    displayBF(root);

    // ======================================
    // TRAVERSALS
    // ======================================

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << "\nPreorder Traversal: ";
    preorder(root);

    cout << "\nPostorder Traversal: ";
    postorder(root);

    cout << endl;

    // Free allocated memory
    destroyTree(root);

    return 0;
}