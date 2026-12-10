#include <iostream>
using namespace std;

void bubbleSort(int arr[], int n) {
    // Base case
    if (n <= 1)
        return;

    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            int temp = arr[i];
            arr[i] = arr[i + 1];
            arr[i + 1] = temp;
        }
    }

    // Recursive call
    bubbleSort(arr, n - 1);
}

int main() {
    int arr[] = {5, 3, 8, 1, 2};
    int n = 5;

    bubbleSort(arr, n);

    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}
