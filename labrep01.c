#include <stdio.h>

int insert(int a[], int n, int idx, int value) {
    for (int i = n; i > idx; i--) {
        a[i] = a[i - 1];
    }
    a[idx] = value;
    return n + 1;
}

int deleteByValue(int a[], int n, int delVal) {
    int delidx = -1;
    for (int i = 0; i < n; i++) {
        if (a[i] == delVal) {
            delidx = i;
            break;
        }
    }
    if (delidx == -1) return n;

    for (int i = delidx; i < n - 1; i++) {
        a[i] = a[i + 1];
    }
    return n - 1;
}

void bubbleSort(int a[], int n) {
    for (int i = n - 1; i >= 1; i--) {
        for (int j = 0; j < i; j++) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int j = i;
        while (j > 0 && a[j - 1] > a[j]) {
            int temp = a[j];
            a[j] = a[j - 1];
            a[j - 1] = temp;
            j--;
        }
    }
}

void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[min]) {
                min = j;
            }
        }
        int temp = a[i];
        a[i] = a[min];
        a[min] = temp;
    }
}

int linearSearch(int a[], int n, int target, int *comps) {
    *comps = 0;
    for (int i = 0; i < n; i++) {
        (*comps)++;
        if (a[i] == target) return i;
    }
    return -1;
}

int binarySearch(int a[], int target, int low, int high, int *comps) {
    if (high >= low) {
        int mid = low + (high - low) / 2;
        (*comps)++;
        if (a[mid] == target) return mid;
        if (target > a[mid]) {
            return binarySearch(a, target, mid + 1, high, comps);
        }
        return binarySearch(a, target, low, mid - 1, comps);
    }
    return -1;
}

void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) {
        printf(" %d", a[i]);
    }
    printf("\n");
}

int main() {
    int n, i, a[100], temp[100], idx, value, delVal, target;

    printf("Enter N: ");
    scanf("%d", &n);

    printf("Enter %d distinct integers: ", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    printf("Enter insertion position (P) and value (X): ");
    scanf("%d %d", &idx, &value);

    printf("Enter value to be deleted: ");
    scanf("%d", &delVal);

    printf("Enter search target: ");
    scanf("%d", &target);

    // 1. Insert & Delete by Value
    n = insert(a, n, idx, value);
    n = deleteByValue(a, n, delVal);

    printf("Updated Array:");
    printArray(a, n);

    // 2. Sorting (copying 'a' each time so each sort runs on the unsorted array)
    for (i = 0; i < n; i++) temp[i] = a[i];
    bubbleSort(temp, n);
    printf("Bubble Sort:");
    printArray(temp, n);

    for (i = 0; i < n; i++) temp[i] = a[i];
    insertionSort(temp, n);
    printf("Insertion Sort:");
    printArray(temp, n);

    for (i = 0; i < n; i++) temp[i] = a[i];
    selectionSort(temp, n);
    printf("Selection Sort:");
    printArray(temp, n);

    // 3. Searching with Comparison Counts
    int linComps = 0, binComps = 0;
    int pos1 = linearSearch(a, n, target, &linComps);
    int pos2 = binarySearch(temp, target, 0, n - 1, &binComps);

    if (pos1 != -1) printf("Linear Search: Found at Index %d (Comparisons: %d)\n", pos1, linComps);
    else printf("Linear Search: Not Found (Comparisons: %d)\n", linComps);

    if (pos2 != -1) printf("Binary Search: Found at Index %d (Comparisons: %d)\n", pos2, binComps);
    else printf("Binary Search: Not Found (Comparisons: %d)\n", binComps);

    return 0;
}
