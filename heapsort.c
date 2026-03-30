#include <stdio.h>

#define MAX 100

int heap[MAX];
int size = 0;

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Insert an element into the heap
void insert(int value) {
    if (size >= MAX) {
        printf("Heap overflow!\n");
        return;
    }
    heap[size] = value;   // Place at the end
    int i = size;
    size++;

    // Bubble up
    while (i != 0 && heap[(i - 1) / 2] < heap[i]) {
        swap(&heap[i], &heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// Delete the maximum element (root of heap)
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

// Heap sort using insert and deleteMax
void heapSort(int arr[], int n) {
    size = 0;

    // Build heap by insertion
    for (int i = 0; i < n; i++) {
        insert(arr[i]);
    }

    // Extract max repeatedly
    for (int i = n - 1; i >= 0; i--) {
        arr[i] = deleteMax();
    }
}

int main() {
   // int arr[] = {12, 3, 17, 8, 34, 25, 1};
    int arr[] = {12, 3, 17, 8, 34};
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
