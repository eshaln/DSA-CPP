#include <iostream>
using namespace std;

// --------------------------------
// AVL TREE
// --------------------------------

// Node Structure
struct node
{
    int data;
    node *left;
    node *right;
    int ht;
};

// --------------------------------
// 1. HEIGHT OF TREE
// --------------------------------

int height(node *T)
{
    int lh, rh;

    if (T == NULL)
        return 0;

    if (T->left == NULL)
        lh = 0;
    else
        lh = 1 + T->left->ht;

    if (T->right == NULL)
        rh = 0;
    else
        rh = 1 + T->right->ht;

    if (lh > rh)
        return lh;

    return rh;
}

// --------------------------------
// 2. BALANCE FACTOR
// --------------------------------

int BF(node *T)
{
    int lh, rh;

    if (T == NULL)
        return 0;

    if (T->left == NULL)
        lh = 0;
    else
        lh = 1 + T->left->ht;

    if (T->right == NULL)
        rh = 0;
    else
        rh = 1 + T->right->ht;

    return lh - rh;
}

// --------------------------------
// 3. ROTATE RIGHT
// --------------------------------

node *rotateright(node *x)
{
    node *y;

    y = x->left;

    x->left = y->right;

    y->right = x;

    x->ht = height(x);
    y->ht = height(y);

    return y;
}

// --------------------------------
// 4. ROTATE LEFT
// --------------------------------

node *rotateleft(node *x)
{
    node *y;

    y = x->right;

    x->right = y->left;

    y->left = x;

    x->ht = height(x);
    y->ht = height(y);

    return y;
}

// --------------------------------
// 5. LL ROTATION
// --------------------------------

node *LL(node *T)
{
    T = rotateright(T);

    return T;
}

// --------------------------------
// 6. RR ROTATION
// --------------------------------

node *RR(node *T)
{
    T = rotateleft(T);

    return T;
}

// --------------------------------
// 7. LR ROTATION
// --------------------------------

node *LR(node *T)
{
    T->left = rotateleft(T->left);

    T = rotateright(T);

    return T;
}

// --------------------------------
// 8. RL ROTATION
// --------------------------------

node *RL(node *T)
{
    T->right = rotateright(T->right);

    T = rotateleft(T);

    return T;
}

// --------------------------------
// 9. AUTOMATIC BALANCING
// --------------------------------

node *balance(node *T)
{
    if (BF(T) > 1)
    {
        // Left subtree is heavy

        if (BF(T->left) >= 0)
            T = LL(T);
        else
            T = LR(T);
    }
    else if (BF(T) < -1)
    {
        // Right subtree is heavy

        if (BF(T->right) <= 0)
            T = RR(T);
        else
            T = RL(T);
    }

    return T;
}

// --------------------------------
// 10. INSERT NEW NODE IN AVL
// --------------------------------

node *insert(node *T, int x)
{
    if (T == NULL)
    {
        T = new node;

        T->data = x;
        T->left = NULL;
        T->right = NULL;
        T->ht = 1;
    }
    else if (x > T->data)
    {
        // Insert in right subtree

        T->right = insert(T->right, x);
    }
    else if (x < T->data)
    {
        // Insert in left subtree

        T->left = insert(T->left, x);
    }
    else
    {
        // Duplicate values not allowed

        return T;
    }

    // Update height
    T->ht = height(T);

    // Balance the tree
    T = balance(T);

    // Update height after rotation
    T->ht = height(T);

    return T;
}

// --------------------------------
// 11. INORDER TRAVERSAL
// --------------------------------

void inorder(node *T)
{
    if (T != NULL)
    {
        inorder(T->left);

        cout << T->data << " ";

        inorder(T->right);
    }
}

// --------------------------------
// 12. PREORDER TRAVERSAL
// --------------------------------

void preorder(node *T)
{
    if (T != NULL)
    {
        cout << T->data << " ";

        preorder(T->left);

        preorder(T->right);
    }
}

// --------------------------------
// 13. POSTORDER TRAVERSAL
// --------------------------------

void postorder(node *T)
{
    if (T != NULL)
    {
        postorder(T->left);

        postorder(T->right);

        cout << T->data << " ";
    }
}

// --------------------------------
// 14. LEVEL ORDER TRAVERSAL
// --------------------------------

// Manual Queue Implementation

struct queueNode
{
    node *data;
    queueNode *next;
};

queueNode *front = NULL;
queueNode *rear = NULL;

void enqueue(node *x)
{
    queueNode *newNode = new queueNode;

    newNode->data = x;
    newNode->next = NULL;

    if (rear == NULL)
    {
        front = rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
}

node *dequeue()
{
    if (front == NULL)
        return NULL;

    queueNode *p = front;

    node *x = p->data;

    front = front->next;

    if (front == NULL)
        rear = NULL;

    delete p;

    return x;
}

void levelOrder(node *T)
{
    if (T == NULL)
        return;

    enqueue(T);

    while (front != NULL)
    {
        node *p = dequeue();

        cout << p->data << " ";

        if (p->left != NULL)
            enqueue(p->left);

        if (p->right != NULL)
            enqueue(p->right);
    }
}

// --------------------------------
// 15. DISPLAY BALANCE FACTORS
// --------------------------------

void displayBF(node *T)
{
    if (T != NULL)
    {
        displayBF(T->left);

        cout << "Node: " << T->data
             << " | Height: " << T->ht
             << " | BF: " << BF(T) << endl;

        displayBF(T->right);
    }
}

// --------------------------------
// MAIN FUNCTION
// --------------------------------

int main()
{
    node *root = NULL;

    // Create initial AVL tree

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 70);
    root = insert(root, 80);

    cout << "Initial AVL Tree:\n";

    cout << "\nInorder: ";
    inorder(root);

    cout << "\n\nBalance Factors:\n";
    displayBF(root);

    // Insert new patient IDs

    cout << "\n\nInserting 10...\n";

    root = insert(root, 10);

    cout << "Inorder: ";
    inorder(root);

    cout << "\nBalance Factors:\n";
    displayBF(root);

    cout << "\n\nInserting 5...\n";

    root = insert(root, 5);

    cout << "Inorder: ";
    inorder(root);

    cout << "\nBalance Factors:\n";
    displayBF(root);

    cout << "\n\nInserting 35...\n";

    root = insert(root, 35);

    cout << "Inorder: ";
    inorder(root);

    cout << "\nBalance Factors:\n";
    displayBF(root);

    // Final Traversals

    cout << "\n\nFinal AVL Tree Traversals:\n";

    cout << "\nInorder: ";
    inorder(root);

    cout << "\nPreorder: ";
    preorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    cout << "\nLevel Order: ";
    levelOrder(root);

    cout << endl;

    return 0;
}