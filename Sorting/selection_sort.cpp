#include <iostream>
using namespace std;

void selection_sort(int arr[], int n) {
    for (int i=0; i<n-1; i++) {
        int index_min = i;
        for (int j=i+1; j<n; j++) {
            if (arr[j] < arr[index_min]) {
                index_min = j;

            }
        }
        swap(arr[index_min], arr[i]);
    }
}
    void display(int arr[], int n) {
        for (int i=0; i<n; i++) {
            cout<<arr[i]<<" ";
        }
    }

int main() {

    int arr[7]={54,33,22,1,6,8,9};
    selection_sort(arr,7);
    display(arr,7);


    }


