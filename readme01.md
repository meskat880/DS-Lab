# Array Record Management System in C

A C program designed to manage an array of $N$ distinct integer records. It supports inserting a record at a specified position, deleting a record by value, sorting the updated records using three classic sorting algorithms, and searching for a target record while tracking element comparisons.

## Features

* **Record Insertion:** Inserts a new distinct integer at a given zero-based index while shifting subsequent elements to the right.
* **Record Deletion:** Searches for a specified value in the array and removes it by shifting remaining elements to the left.
* **Independent Sorting:** Sorts the updated array in ascending order using:
  * **Bubble Sort**
  * **Insertion Sort**
  * **Selection Sort**
* **Searching with Comparison Tracking:**
  * **Linear Search:** Scans the updated *unsorted* array sequentially and counts element comparisons.
  * **Binary Search:** Searches the *sorted* array recursively and counts element comparisons.

## Input Format

1. An integer `N` representing the number of initial records.
2. `N` distinct space-separated integers.
3. Two integers `P` (zero-based insertion index) and `X` (new distinct value to insert).
4. An integer representing the value to be deleted.
5. An integer representing the search target.

## Output Format

* `Updated Array:` Elements after insertion and deletion.
* `Bubble Sort:` Sorted elements using Bubble Sort.
* `Insertion Sort:` Sorted elements using Insertion Sort.
* `Selection Sort:` Sorted elements using Selection Sort.
* `Linear Search:` Index where the target was found (or `Not Found`) along with the comparison count.
* `Binary Search:` Index where the target was found (or `Not Found`) along with the comparison count.

## Example

### Input
```text
7
42 15 33 8 27 19 50
3 24
33
42
```

### Output
```text
Updated Array: 42 15 24 8 27 19 50
Bubble Sort: 8 15 19 24 27 42 50
Insertion Sort: 8 15 19 24 27 42 50
Selection Sort: 8 15 19 24 27 42 50
Linear Search: Found at Index 0 (Comparisons: 1)
Binary Search: Found at Index 5 (Comparisons: 2)
```

## Compilation and Execution

Compile the program using `gcc`:
```bash
gcc main.c -o record_manager
```

Run the executable:
```bash
./record_manager
```

## Time & Space Complexity

| Operation | Time Complexity | Space Complexity |
| :--- | :---: | :---: |
| Insertion | $O(N)$ | $O(1)$ |
| Deletion (by value) | $O(N)$ | $O(1)$ |
| Bubble Sort | $O(N^2)$ | $O(1)$ |
| Insertion Sort | $O(N^2)$ | $O(1)$ |
| Selection Sort | $O(N^2)$ | $O(1)$ |
| Linear Search | $O(N)$ | $O(1)$ |
| Binary Search | $O(\log N)$ | $O(\log N)$ |
