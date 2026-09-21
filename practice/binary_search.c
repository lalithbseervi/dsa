#include <stdio.h>

int binary_search(int arr[], int size, int search_element) {
    int high = size - 1, low = 0, mid;

    while (low <= high) {
        mid = low + (high - low) / 2;

        if (arr[mid] == search_element)
            return mid;
        else if (arr[mid] < search_element)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

void main() {
    int arr[] = { -1, 3, 10, 12, 39 };
    int n = sizeof(arr) / sizeof(int);
    int search_element;

    printf("Enter the search element: ");
    scanf("%d", &search_element);

    int index = binary_search(arr, n, search_element);

    if (index != -1) {
        printf("Element %d was found at index %d, position %d\n", arr[index], index, index + 1);
    } else {
        printf("Element %d was not found in the array.\n", search_element);
    }
}