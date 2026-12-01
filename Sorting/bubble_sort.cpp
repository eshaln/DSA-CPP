#include <iostream>
using namespace std;
void bubble_sort(int arr[], int n) {
    int temp;
    for (int i=0; i<5-1; i++) {
        for (int j=0;j<5-i-1;j++) {
            if (arr[j] > arr[j+1]) {
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }

    }

}

int main() {
    int arr[5]={5,3,8,2,1};
   bubble_sort(arr,5);
    cout<<"Sorted Array"<<endl;
    for (int i=0; i<5; i++) {
        cout<<arr[i]<<" ";
    }
    return 0;
}