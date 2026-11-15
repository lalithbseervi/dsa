#include <stdio.h>

int arr[] = { 1, 2, 3, 4, 5 };

int binary_search(int arr[], int n, int key) {
    int low = 0, high = n - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (arr[mid] == key)
            return mid;
        else if (arr[mid] > key)
            high = mid - 1;
        else
            low = mid + 1;
    }

    return -1;
}

int main() {
    int key = -1;
    int n = sizeof(arr) / sizeof(int);
    int result = binary_search(arr, n, key);

    if (result != -1) {
        printf("Element %d found at index %d\n", key, result);
    } else {
        printf("Element %d was not found in the array\n", key);
    }
    
    return 0;
}