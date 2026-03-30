#include <stdio.h>

#define MAX 100

// Global heap array and size
int heap[MAX];
int size = 0;

// Utility: swap two integers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Insert into max heap
void insert(int value) {
    if (size >= MAX) {
        printf("Heap overflow!\n");
        return;
    }

    heap[size] = value;   // Place at end
    int i = size;
    size++;

    // Heapify (Bubble up)
    while (i > 0 && heap[(i - 1) / 2] < heap[i]) {
        swap(&heap[i], &heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// Delete max (root of heap)
int deleteMax() {
    if (size <= 0) {
        printf("Heap underflow!\n");
        return -1;
    }

    int max = heap[0];
    heap[0] = heap[size - 1];
    size--;

    // Heapify down
    int i = 0;
    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if (left < size && heap[left] > heap[largest])
            largest = left;
        if (right < size && heap[right] > heap[largest])
            largest = right;

        if (largest != i) {
            swap(&heap[i], &heap[largest]);
            i = largest;
        } else {
            break;
        }
    }

    return max;
}

// Heap sort using insert + deleteMax
void heapSort(int arr[], int n) {
    size = 0;

    // Build heap
    for (int i = 0; i < n; i++) {
        insert(arr[i]);
    }

    // Extract max repeatedly
    for (int i = n - 1; i >= 0; i--) {
        arr[i] = deleteMax();
    }
}
/* Heap insertion program : For testing - just uncomment this main method and comment main method for deletion */
int main() {
  //int arr[]= {45, 12, 78, 3, 99, 24, 67, 1, 88, 34, 56, 23, 90, 11, 72, 5, 101, 19, 63, 8, 120, 44, 2, 77, 36, 14, 81, 27, 95, 6, 109, 32, 50, 17, 70, 9, 115, 21, 60, 4, 100, 29, 48, 16, 74, 7, 111, 25, 65, 10, 118, 40, 52, 13, 83, 28, 97, 15, 106, 31, 54, 18, 68, 20, 116, 22, 61, 26, 103, 30, 46, 33, 75, 35, 112, 37, 64, 38, 108, 39, 49, 41, 71, 42, 117, 43, 62, 47, 104, 51, 55, 53, 73, 57, 114, 58, 66, 59, 107, 76, 79, 80, 82, 84, 85, 86, 87, 89, 91, 92, 93, 94, 96, 98, 102, 105, 110, 113, 119};
  int arr[] = {3,4,2,10};  
 // int arr[] = {12, 3, 17, 8, 34, 25, 1,2,4,22,15,99,77,51,66,53,89,90,811};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    heapSort(arr, n);

    printf("Sorted array (Heap Sort):\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}



/* main method for deletion : This method will delete MAX heap data. 
For insertion and deletion please flip comment in these two main method */

// int main() {
//     // Build heap by inserting
//     insert(12);
//     insert(3);
//     insert(17);
//     insert(8);
//     insert(34);
//     insert(25);
//     insert(1);

//     printf("Heap before deletion:\n");
//     for (int i = 0; i < size; i++)
//         printf("%d ", heap[i]);
//     printf("\n");

//     // Apply delete operation
//     int maxValue = deleteMax();
//     printf("Deleted max value: %d\n", maxValue);

//     printf("Heap after deletion:\n");
//     for (int i = 0; i < size; i++)
//         printf("%d ", heap[i]);
//     printf("\n");

//     return 0;
// }