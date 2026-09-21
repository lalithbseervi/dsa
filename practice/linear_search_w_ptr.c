#include <stdio.h>

int linear_search(int *arr, int size, int search_element) {
    for (int i = 0; i < size; i++) {
        if (*(arr + i) == search_element) // also works with arr[i]
            return i;
    }
    return -1;
}

void main() {
    int arr[] = { 12, 10, -1, 3, 39 };
    int n = sizeof(arr) / sizeof(int);
    int search_element;

    printf("Enter the element to be searched: ");
    scanf("%d", &search_element);

    int index = linear_search(&arr, n, search_element);
    if (index != -1) {
        printf("Element %d found at index %d, position %d\n", arr[index], index, index + 1);
    } else {
        printf("Element %d was not found in the array\n", search_element);
    }
}