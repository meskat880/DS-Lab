# Service Request Management System (Queue & Stack)

A C program that manages incoming customer service requests and maintains a recovery history of processed requests. To evaluate and verify consistency across different memory models, both the **Queue** and **Stack** are implemented independently using **Arrays** and **Singly Linked Lists**.

## Overview

* **Pending Requests (Queue - FIFO):** Requests are processed in the exact order they arrive (`front` to `rear`).
* **Processing History (Stack - LIFO):** Completed requests are pushed onto a history stack (`top`) so the most recently processed request can be recovered first.
* **Dual Synchronization:** Every operation updates both the Array-based and Singly Linked List-based structures simultaneously, verifying that both produce identical final states.

## Supported Operations

| Command | Description |
| :--- | :--- |
| `ADD X` | Inserts a new request with unique integer ID `X` at the rear of both waiting queues. |
| `SERVE` | Removes the oldest request from the front of both queues and pushes it onto the top of both history stacks. Prints `SERVE: Not Possible` if the queues are empty. |
| `REOPEN` | Pops the most recently processed request from the top of both stacks and enqueues it at the rear of both waiting queues. Prints `REOPEN: Not Possible` if the stacks are empty. |

## Input Format

1. The first line contains two integers `N` (number of initial requests) and `Q` (number of operations).
2. The second line contains `N` space-separated unique integer request IDs.
3. The next `Q` lines each specify one of the operations (`ADD X`, `SERVE`, or `REOPEN`).

## Output Format

* Any invalid operation (`SERVE` on an empty queue or `REOPEN` on an empty stack) prints `<OPERATION>: Not Possible` immediately without modifying existing records.
* After all `Q` operations complete, the program displays the remaining elements of:
  1. `Array Queue` (front to rear)
  2. `Linked Queue` (front to rear)
  3. `Array Stack` (top to bottom)
  4. `Linked Stack` (top to bottom)
* If a structure contains no elements, it prints `Empty`.

## Compilation and Execution

Compile the source file using `gcc`:

```bash
gcc main.c -o request_manager
```

Run the compiled executable:

```bash
./request_manager
```

## Example Test Cases

### Case #1
**Input:**
```text
4 8
11 22 33 44
SERVE
ADD 55
SERVE
SERVE
REOPEN
ADD 66
SERVE
REOPEN
```

**Output:**
```text
Array Queue: 55 33 66 44
Linked Queue: 55 33 66 44
Array Stack: 22 11
Linked Stack: 22 11
```

### Case #2
**Input:**
```text
2 6
7 9
SERVE
SERVE
SERVE
REOPEN
REOPEN
REOPEN
```

**Output:**
```text
SERVE: Not Possible
REOPEN: Not Possible
Array Queue: 9 7
Linked Queue: 9 7
Array Stack: Empty
Linked Stack: Empty
```