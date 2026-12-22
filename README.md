# Courier Parcel Delivery System (C)

**Course:** INSY 8321 — Data Structures and Algorithms, AUCA, semester 1, 2026–2027.

A command-line classroom project for managing courier parcels. The source includes the submitted Question 1 and Question 3 versions and the integrated practice version. Sample sender and receiver names have been anonymized for public sharing.

## Assignment questions (paraphrased)
- **Question 1 — arrays and record management:** Model a parcel record, load sample records, add and display parcels, reject duplicate IDs or a full register, update and delete records, and validate input.
- **Question 3 — searching and sorting:** Find records using linear and binary search; sort by tracking ID before binary search; demonstrate bubble sort by delivery fee in both directions.
- The wider integrated practice program also demonstrates a linked delivery list, circular dispatch queue, and stack-based undo/history.

## Skills
C structs, arrays, pointers, dynamic allocation and freeing memory, FIFO and LIFO, searching and sorting, input validation, basic complexity analysis.

## Run locally
Compile each file independently because each defines its own `main`:

```bash
gcc -std=c11 -Wall -Wextra question-1-array-register.c -lm -o q1
./q1
gcc -std=c11 -Wall -Wextra question-3-search-and-sort.c -lm -o q3
./q3
gcc -std=c11 -Wall -Wextra courier-system.c -lm -o courier
./courier
```

Use the menu to demonstrate successful and invalid input, duplicate tracking IDs, missing records and exit. The program is in-memory and educational, not a real parcel tracking service.

## Verification
All three source files compiled with GCC using `-std=c11 -Wall -Wextra` and were launched in a smoke test when preparing this public snapshot. This is not exhaustive test coverage.

### Practical viva checklist from the original guidance (paraphrased)
The guidance asks students to present startup and validation, explain the fixed-capacity array and show insertion/update/deletion, demonstrate singly linked list operations including allocation and deletion, fill and drain a circular FIFO queue, show linear/binary search and bubble sorting, and use a LIFO history stack to undo updates/deletions. Draw flowcharts for relevant operations. The integrated practice file demonstrates the five structures; the submitted variants correspond to array handling and search/sort.
