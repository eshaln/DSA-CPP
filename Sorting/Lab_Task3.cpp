#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int value) {
        data = value;
        next = nullptr;
    }
};

void bubbleSort(Node* head) {
    if (head == nullptr)
        return;

    bool swapped;

    do {
        swapped = false;
        Node* current = head;

        while (current->next != nullptr) {

            if (current->data > current->next->data) {
                int temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;

                swapped = true;
            }

            current = current->next;
        }

    } while (swapped);
}

void display(Node* head) {
    while (head != nullptr) {
        cout << head->data << " ";
        head = head->next;
    }
}

int main() {
    Node* head = new Node(5);
    head->next = new Node(3);
    head->next->next = new Node(8);
    head->next->next->next = new Node(1);

    bubbleSort(head);
    display(head);

    return 0;
}