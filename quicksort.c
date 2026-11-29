#include <stdio.h>

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Partition function using the first element as pivot
int partition(int A[], int lb, int ub) {
    int pivot = A[lb];
    int start = lb;
    int end = ub;

    while (start < end) {
        while (A[start] <= pivot && start < ub) {
            start++;
        }
        while (A[end] > pivot) {
            end--;
        }
        if (start < end) {
            swap(&A[start], &A[end]);
        }
    }
    swap(&A[lb], &A[end]);
    return end;
}

// QuickSort function
void quickSort(int A[], int lb, int ub) {
    if (lb < ub) {
        int loc = partition(A, lb, ub);
        quickSort(A, lb, loc - 1);
        quickSort(A, loc + 1, ub);
    }
}

int main() {
    int n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int A[n];
    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &A[i]);
    }

    quickSort(A, 0, n - 1);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", A[i]);
    }
    printf("\n");

    return 0;
}
