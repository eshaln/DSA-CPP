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

Node* insertionSort(Node* head) {

    Node* sorted = nullptr;
    Node* current = head;

    while (current != nullptr) {

        Node* nextNode = current->next;

        // Insert at beginning
        if (sorted == nullptr ||
            current->data < sorted->data) {

            current->next = sorted;
            sorted = current;
            }

        // Insert at correct position
        else {
            Node* temp = sorted;

            while (temp->next != nullptr &&
                   temp->next->data <= current->data) {

                temp = temp->next;
                   }

            current->next = temp->next;
            temp->next = current;
        }

        current = nextNode;
    }

    return sorted;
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

    head = insertionSort(head);

    display(head);

    return 0;
}
