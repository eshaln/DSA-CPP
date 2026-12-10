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

void selectionSort(Node* head) {

    Node* current = head;

    while (current != nullptr) {

        Node* minNode = current;
        Node* temp = current->next;

        while (temp != nullptr) {

            if (temp->data < minNode->data) {
                minNode = temp;
            }

            temp = temp->next;
        }

        int value = current->data;
        current->data = minNode->data;
        minNode->data = value;

        current = current->next;
    }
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

    selectionSort(head);
    display(head);

    return 0;
}