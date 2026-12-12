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
// 5. ORDINARY BST INSERTION
// ==========================================

node* insertBST(node *T, int value)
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

    if (value < T->data)
    {
        T->left = insertBST(T->left, value);
    }
    else if (value > T->data)
    {
        T->right = insertBST(T->right, value);
    }
    else
    {
        return T;
    }

    // Update height, but do not rotate
    updateHeight(T);

    return T;
}

// ==========================================
// 6. RIGHT ROTATION
// ==========================================

node* rotateRight(node *T)
{
    node *newRoot = T->left;

    // Subtree to be transferred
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
// 7. LEFT ROTATION
// ==========================================

node* rotateLeft(node *T)
{
    node *newRoot = T->right;

    // Subtree to be transferred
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
// 8. BALANCE FUNCTION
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
// 9. AVL INSERTION
// ==========================================

node* insertAVL(node *T, int value)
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
        T->left = insertAVL(T->left, value);
    }
    else if (value > T->data)
    {
        T->right = insertAVL(T->right, value);
    }
    else
    {
        cout << "Duplicate registration number: "
             << value << endl;

        return T;
    }

    // Update height
    updateHeight(T);

    // Detect and correct imbalance
    T = balance(T);

    return T;
}

// ==========================================
// 10. INORDER TRAVERSAL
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
// 11. PREORDER TRAVERSAL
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
// 12. POSTORDER TRAVERSAL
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
// 14. DISPLAY HEIGHT AND BF
// ==========================================

void displayBF(node *T)
{
    if (T == NULL)
        return;

    displayBF(T->left);

    cout << "Registration No: " << T->data
         << " | Height: " << T->ht
         << " | BF: " << BF(T) << endl;

    displayBF(T->right);
}

// ==========================================
// 15. SEARCH AND COUNT COMPARISONS
// ==========================================

bool search(node *T, int value, int &comparisons)
{
    while (T != NULL)
    {
        comparisons++;

        if (value == T->data)
            return true;

        if (value < T->data)
            T = T->left;
        else
            T = T->right;
    }

    return false;
}


// ==========================================
// 17. MAIN FUNCTION
// ==========================================

int main()
{
    node *bstRoot = NULL;
    node *avlRoot = NULL;

    // ======================================
    // BUILD ORDINARY BST
    // ======================================

    cout << "========== ORDINARY BST ==========\n";

    bstRoot = insertBST(bstRoot, 100);
    bstRoot = insertBST(bstRoot, 200);
    bstRoot = insertBST(bstRoot, 300);
    bstRoot = insertBST(bstRoot, 400);
    bstRoot = insertBST(bstRoot, 500);

    cout << "\nOriginal BST:\n";
    displayTree(bstRoot, 0);

    cout << "\nBST Height and Balance Factors:\n";
    displayBF(bstRoot);

    // ======================================
    // BUILD AVL TREE
    // ======================================

    cout << "\n========== CONSTRUCTING AVL TREE ==========\n";

    int values[] = {100, 200, 300, 400, 500};

    for (int i = 0; i < 5; i++)
    {
        cout << "\nInserting: " << values[i] << endl;

        avlRoot = insertAVL(avlRoot, values[i]);

        cout << "Current AVL Tree:\n";
        displayTree(avlRoot, 0);
    }

    // ======================================
    // INSERT ADDITIONAL REGISTRATION NUMBERS
    // ======================================

    int extraValues[] = {250, 350, 275};

    cout << "\n========== ADDITIONAL INSERTIONS ==========\n";

    for (int i = 0; i < 3; i++)
    {
        cout << "\nInserting: " << extraValues[i] << endl;

        avlRoot = insertAVL(avlRoot, extraValues[i]);

        cout << "Current AVL Tree:\n";
        displayTree(avlRoot, 0);
    }

    // ======================================
    // FINAL AVL TREE
    // ======================================

    cout << "\n========== FINAL AVL TREE ==========\n";

    displayTree(avlRoot, 0);

    cout << "\nFinal Height and Balance Factors:\n";
    displayBF(avlRoot);

    // ======================================
    // TRAVERSALS
    // ======================================

    cout << "\nInorder Traversal: ";
    inorder(avlRoot);

    cout << "\nPreorder Traversal: ";
    preorder(avlRoot);

    cout << "\nPostorder Traversal: ";
    postorder(avlRoot);

    cout << endl;

    // ======================================
    // SEARCH COMPARISON
    // ======================================

    int target = 500;

    int bstComparisons = 0;
    int avlComparisons = 0;

    bool bstFound = search(
        bstRoot, target, bstComparisons
    );

    bool avlFound = search(
        avlRoot, target, avlComparisons
    );

    cout << "\n========== SEARCH COMPARISON ==========\n";

    cout << "Searching for: " << target << endl;

    cout << "\nOrdinary BST:\n";

    if (bstFound)
        cout << "Registration number found." << endl;
    else
        cout << "Registration number not found." << endl;

    cout << "Node comparisons: "
         << bstComparisons << endl;

    cout << "\nAVL Tree:\n";

    if (avlFound)
        cout << "Registration number found." << endl;
    else
        cout << "Registration number not found." << endl;

    cout << "Node comparisons: "
         << avlComparisons << endl;

    // ======================================
    // FREE MEMORY
    // ======================================



    return 0;
}