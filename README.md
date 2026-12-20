# DSA Assignment 3 — Real-World Data Structures

**University:** University of Haripur  
**Department:** Information Technology  
**Course:** Data Structures and Algorithms  
**Project:** Pharmacy Service Counter Management System  
**Student:** Usman Sharif  
**Roll Number:** F24-0637  
**Section:** C  

## Project Overview
This C++ project models a pharmacy service counter. It demonstrates a queue, a priority queue, a deque, and searching customer records. The data structures are implemented manually using linked lists and arrays.

## Personalized Parameters
- Last two roll-number digits (RR): `37`
- Tens digit (T): `3`
- Units digit (U): `7`
- Number of records: `N = 8 + (37 mod 5) = 10`
- VIP record ID: `3799`
- Existing search ID: `3708`
- Missing search ID: `3700`
- Priority formula: `Priority(k) = ((k × (U + 2) + T) mod 3) + 1`
- With U=7 and T=3, all generated records receive priority `1`.

## Source Code Files

| File | Implementation |
|---|---|
| `Part1_Queue_SinglyLinkedList.cpp` | FIFO queue using a manually implemented singly linked list; enqueue, dequeue, front, display and underflow test. |
| `Part2_PriorityQueue_SortedLinkedList.cpp` | Priority queue using a sorted singly linked list; priority 1 is highest and equal priorities preserve arrival order. |
| `Part3_Deque_DoublyLinkedList.cpp` | Deque using a doubly linked list; insert/delete at front and rear; includes VIP record 3799. |
| `Part4_Linear_Binary_Search.cpp` | Linear search on original records; bubble sort followed by binary search; counts comparisons. |

## Requirements
- C++ compiler supporting C++11 or later (for example, g++).
- Windows PowerShell, VS Code terminal, or another C++ environment.

## Compile and Run
Open a terminal in the `Source_Code` folder. Compile one file at a time:

```powershell
g++ -std=c++11 Part1_Queue_SinglyLinkedList.cpp -o part1
.\part1.exe

g++ -std=c++11 Part2_PriorityQueue_SortedLinkedList.cpp -o part2
.\part2.exe

g++ -std=c++11 Part3_Deque_DoublyLinkedList.cpp -o part3
.\part3.exe

g++ -std=c++11 Part4_Linear_Binary_Search.cpp -o part4
.\part4.exe
```

## Expected Demonstrations
- Part 1 inserts ten records in FIFO order, removes the first three, displays the new front and size, then tests an empty-queue dequeue.
- Part 2 inserts all ten records into a priority-ordered linked list and serves them. All priorities are 1 for this roll number, so arrival order is retained.
- Part 3 inserts records 3701–3710 at the rear, inserts VIP 3799 at the front, deletes from the rear, and demonstrates rear insertion and front deletion.
- Part 4 searches for 3708 (present) and 3700 (absent), using linear search and binary search after bubble sorting.

## Repository Contents
- `README.md` — project overview and instructions.
- `Source_Code/` — four C++ source files.

**Note:** Upload genuine screenshots of your own program runs and any required handwritten diagram/report separately. Do not present sample or generated images as screenshots of actual execution.
