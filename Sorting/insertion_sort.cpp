#include <iostream>
using namespace std;

void insertion_sort(int arr[], int n) {
    for (int p = 1; p < n; p++) {
        int key = arr[p];
        int j = p - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

void display(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
}

int main() {
    int arr[5] = {5, 3, 8, 2, 1};
    insertion_sort(arr, 5);
    display(arr, 5);
    return 0;
}