/*
   Student Name: Ishimwe Yves Julio
   Project No.: 19
   System Title: Courier Parcel Delivery System
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* Capacities And String Length Constants */
#define MAX_PARCELS 50
#define MAX_QUEUE    5
#define MAX_STACK   20
#define NAME_LEN    40
#define DEST_LEN    30
#define SERV_LEN    30
#define OP_LEN      10
/* Data Structures */

/* Q1: Main parcel record stored in the array register */
typedef struct {
    int   trackingId;
    char  senderName[NAME_LEN];
    char  receiverName[NAME_LEN];
    char  destination[DEST_LEN];
    float weightKg;
    float deliveryFee;
} Parcel;

/* Q2: Self-referential node for the singly linked list (out for delivery) */
typedef struct Node {
    Parcel data;
    struct Node *next;
} Node;

/* Q3: Individual dispatch counter request item */
typedef struct {
    int  tokenNo;
    int  trackingId;
    char serviceType[SERV_LEN];
} DispatchRequest;

typedef struct {
    DispatchRequest items[MAX_QUEUE];
    int front;
    int rear;
    int count;
} CircularQueue;

/* Q5: Stack entry saving previous parcel state and operation type */
typedef struct {
    Parcel oldState;
    char   operation[OP_LEN];
} StackEntry;

/* Global Variables */
Parcel reg[MAX_PARCELS];
int    parcelCount = 0;
Node  *head = NULL;
CircularQueue dispatchQueue;
int    nextToken = 1;
StackEntry history[MAX_STACK];
int    top = -1;
/* Function Prototypes */
/* Input validation and display helpers */
int   readLine(char *buf, int size);
int   readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, int allowZero);
void  readText(const char *prompt, char *buf, int size);
void  readParcelDetails(Parcel *p);
void  printTableHeader(void);
void  printParcelRow(const Parcel *p);

/* Q5: Stack helpers (declared early because Q1 update/delete call push) */
int   push(Parcel oldState, const char *operation);
int   pop(StackEntry *entry);
void  undoLast(void);
void  displayHistory(void);
void  stackMenu(void);

/* Q1: Array register operations */
int   findIndexById(int trackingId);
int   insertRecord(Parcel p);
void  insertRecordMenu(void);
void  displayRecords(void);
void  updateRecord(void);
void  deleteRecord(void);
void  loadSampleData(void);
void  arrayMenu(void);

/* Q2: Singly linked list operations */
Node *createNode(Parcel p);
int   existsInDeliveryList(int trackingId);
void  updateDeliveryList(Parcel p);
int   existsInQueue(int trackingId);
void  insertAtBeginning(Parcel p);
void  insertAtEnd(Parcel p);
void  addDeliveryMenu(int atEnd);
void  deleteFromDeliveryList(int trackingId);
void  displayDeliveryList(void);
void  freeDeliveryList(void);
void  listMenu(void);

void  initQueue(CircularQueue *q);
int   enqueue(CircularQueue *q, DispatchRequest req);
int   dequeue(CircularQueue *q, DispatchRequest *req);
void  displayQueue(const CircularQueue *q);
void  queueMenu(void);

/* Q4: Searching and sorting operations */
int   linearSearch(int key);
void  sortByTrackingId(void);
int   binarySearch(int key);
void  bubbleSortByFee(int ascending);
void  searchSortMenu(void);

/* Input Validation And Display Helpers */

/* Reads one line and rejects overlong input. */
int readLine(char *buf, int size) {
    size_t len;
    int ch;

    if (fgets(buf, size, stdin) == NULL) {
        freeDeliveryList();
        printf("\nInput ended. All memory released. Goodbye.\n");
        exit(0);
    }

    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        if (len > 1 && buf[len - 2] == '\r') {
            buf[len - 2] = '\0';
        }
        return 1;
    }

    ch = getchar();
    if (ch == '\n' || ch == EOF) {
        return 1;
    }
    if (ch == '\r') {
        ch = getchar();
        if (ch == '\n' || ch == EOF) {
            return 1;
        }
    }
    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }
    return 0;
}

/* Reads an integer within the allowed range. */
int readInt(const char *prompt, int min, int max) {
    char line[64];
    char *end;
    long val;

    while (1) {
        printf("%s", prompt);
        if (!readLine(line, sizeof(line))) {
            printf("  Input is too long. Please try again.\n");
            continue;
        }
        val = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\r' || *end == '\t') {
            end++;
        }
        if (end != line && *end == '\0' && val >= min && val <= max) {
            return (int)val;
        }
        printf("  Invalid input. Enter a whole number between %d and %d.\n", min, max);
    }
}

/* Reads a valid finite amount. */
float readFloat(const char *prompt, int allowZero) {
    char line[64];
    char *end;
    float val;

    while (1) {
        printf("%s", prompt);
        if (!readLine(line, sizeof(line))) {
            printf("  Input is too long. Please try again.\n");
            continue;
        }
        val = strtof(line, &end);
        while (*end == ' ' || *end == '\r' || *end == '\t') {
            end++;
        }
        if (end != line && *end == '\0' && isfinite(val)) {
            if (allowZero && val >= 0.0f) {
                return val;
            }
            if (!allowZero && val > 0.0f) {
                return val;
            }
        }
        if (allowZero) {
            printf("  Invalid input. Enter a finite non-negative amount.\n");
        } else {
            printf("  Invalid input. Enter a finite positive value greater than 0.\n");
        }
    }
}

/* Reads non-empty text. */
void readText(const char *prompt, char *buf, int size) {
    int i, hasNonSpace;

    while (1) {
        printf("%s", prompt);
        if (!readLine(buf, size)) {
            printf("  Input is too long. Maximum length is %d characters.\n", size - 1);
            continue;
        }

        hasNonSpace = 0;
        for (i = 0; buf[i] != '\0'; i++) {
            if (buf[i] != ' ' && buf[i] != '\t') {
                hasNonSpace = 1;
                break;
            }
        }
        if (hasNonSpace) {
            return;
        }
        printf("  This field cannot be empty.\n");
    }
}

/* Reads the parcel details. */
void readParcelDetails(Parcel *p) {
    readText("  Sender full name    : ", p->senderName, NAME_LEN);
    readText("  Receiver full name  : ", p->receiverName, NAME_LEN);
    readText("  Destination         : ", p->destination, DEST_LEN);
    p->weightKg    = readFloat("  Weight (kg)         : ", 0);
    p->deliveryFee = readFloat("  Delivery fee (RWF)  : ", 1);
}

/* Prints the parcel table headings. */
void printTableHeader(void) {
    printf("  %-6s %-18s %-18s %-13s %7s %10s\n",
           "TrkID", "Sender", "Receiver", "Destination", "Wt(kg)", "Fee(RWF)");
    printf("  ----------------------------------------------------------------------------\n");
}

/* Prints one parcel record. */
void printParcelRow(const Parcel *p) {
    printf("  %-6d %-18s %-18s %-13s %7.1f %10.0f\n",
           p->trackingId, p->senderName, p->receiverName,
           p->destination, p->weightKg, p->deliveryFee);
}

/* ============================================================================
   Q5: STACK HELPERS (PUSH & POP)
   ============================================================================ */

/* Saves the previous state of a parcel before UPDATE or DELETE. */
int push(Parcel oldState, const char *operation) {
    if (top == MAX_STACK - 1) {
        printf("  Stack overflow: undo history is full. Change cancelled.\n");
        return 0;
    }
    top++;
    history[top].oldState = oldState;
    strcpy(history[top].operation, operation);
    return 1;
}

/* Removes the top history entry. */
int pop(StackEntry *entry) {
    if (top == -1) {
        return 0;
    }
    *entry = history[top];
    top--;
    return 1;
}

/* ============================================================================
   Q1: PARCEL REGISTER (ARRAY OPERATIONS)
   ============================================================================ */

/* Finds a parcel by tracking ID. */
int findIndexById(int trackingId) {
    int i;
    for (i = 0; i < parcelCount; i++) {
        if (reg[i].trackingId == trackingId) {
            return i;
        }
    }
    return -1;
}

/* Adds a parcel to the register. */
int insertRecord(Parcel p) {
    if (parcelCount == MAX_PARCELS) {
        printf("  Register is full. Cannot add parcel %d.\n", p.trackingId);
        return 0;
    }
    if (findIndexById(p.trackingId) != -1) {
        printf("  Duplicate tracking ID %d. Record rejected.\n", p.trackingId);
        return 0;
    }
    reg[parcelCount] = p;
    parcelCount++;
    return 1;
}

/* Reads and adds a new parcel. */
void insertRecordMenu(void) {
    Parcel p;

    if (parcelCount == MAX_PARCELS) {
        printf("  Register is full. Cannot add more parcels.\n");
        return;
    }
    p.trackingId = readInt("  Tracking ID (100-99999): ", 100, 99999);
    if (findIndexById(p.trackingId) != -1) {
        printf("  Duplicate tracking ID %d. Record rejected.\n", p.trackingId);
        return;
    }
    readParcelDetails(&p);
    if (insertRecord(p)) {
        printf("  Parcel %d added successfully.\n", p.trackingId);
    }
}

/* Displays all registered parcels. */
void displayRecords(void) {
    int i;
    if (parcelCount == 0) {
        printf("  The parcel register is empty.\n");
        return;
    }
    printTableHeader();
    for (i = 0; i < parcelCount; i++) {
        printParcelRow(&reg[i]);
    }
    printf("  Total parcels: %d\n", parcelCount);
}

/* Updates a parcel and saves its old state. */
void updateRecord(void) {
    int id = readInt("  Tracking ID to update: ", 100, 99999);
    int idx = findIndexById(id);

    if (idx == -1) {
        printf("  Parcel %d not found.\n", id);
        return;
    }
    if (!push(reg[idx], "UPDATE")) {
        return;
    }
    printf("  Enter new details for parcel %d:\n", id);
    readParcelDetails(&reg[idx]);
    updateDeliveryList(reg[idx]);
    printf("  Record updated successfully.\n");
}

/* Deletes a parcel and shifts later records left. */
void deleteRecord(void) {
    int id = readInt("  Tracking ID to delete: ", 100, 99999);
    int idx = findIndexById(id);
    int j;

    if (idx == -1) {
        printf("  Parcel %d not found.\n", id);
        return;
    }
    if (existsInDeliveryList(id) || existsInQueue(id)) {
        printf("  Parcel %d is in the delivery list or dispatch queue. Process it before deleting.\n", id);
        return;
    }
    if (!push(reg[idx], "DELETE")) {
        return;
    }
    for (j = idx; j < parcelCount - 1; j++) {
        reg[j] = reg[j + 1];
    }
    parcelCount--;
    printf("  Parcel %d deleted. %d record(s) remain.\n", id, parcelCount);
}

/* Loads the 10 sample parcels. */
void loadSampleData(void) {
    Parcel samples[10] = {
        {142, "Sender 1",   "Receiver 1",     "Gasabo",     2.5f,  4500.0f},
        {104, "Sender 2",    "Receiver 2",   "Kicukiro",   1.2f,  2500.0f},
        {158, "Sender 3",   "Receiver 3",  "Musanze",    6.0f,  9500.0f},
        {117, "Sender 4",    "Receiver 4",   "Huye",       3.4f,  6000.0f},
        {130, "Sender 5", "Receiver 5",   "Rubavu",     8.5f, 12000.0f},
        {175, "Sender 6",  "Receiver 6",     "Nyarugenge", 0.8f,  2000.0f},
        {121, "Sender 7",  "Receiver 7", "Rwamagana",  4.0f,  5500.0f},
        {163, "Sender 8", "Receiver 8",   "Muhanga",    2.0f,  3500.0f},
        {109, "Sender 9",   "Receiver 9",    "Nyagatare",  7.2f, 11000.0f},
        {150, "Sender 10",    "Receiver 10",     "Rusizi",     5.1f,  8500.0f}
    };
    int i;
    for (i = 0; i < 10; i++) {
        insertRecord(samples[i]);
    }
}

/* Sub-menu for Q1 Array Parcel Register operations. */
void arrayMenu(void) {
    int choice;
    do {
        printf("\n--- Q1 Parcel Register (Array) ---\n");
        printf("  1. Insert new parcel\n");
        printf("  2. Display all parcels\n");
        printf("  3. Update parcel by tracking ID\n");
        printf("  4. Delete parcel by tracking ID\n");
        printf("  0. Back to main menu\n");
        choice = readInt("  Choice: ", 0, 4);

        switch (choice) {
            case 1: insertRecordMenu(); break;
            case 2: displayRecords();   break;
            case 3: updateRecord();     break;
            case 4: deleteRecord();     break;
        }
    } while (choice != 0);
}

/* ============================================================================
   Q2: PARCELS OUT FOR DELIVERY (SINGLY LINKED LIST OPERATIONS)
   ============================================================================ */

/* Creates a list node and checks memory allocation. */
Node *createNode(Parcel p) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("  Memory allocation failed.\n");
        return NULL;
    }
    newNode->data = p;
    newNode->next = NULL;
    return newNode;
}

/* Checks whether a parcel is already in the list. */
int existsInDeliveryList(int trackingId) {
    Node *curr = head;
    while (curr != NULL) {
        if (curr->data.trackingId == trackingId) {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

/* Updates the parcel copy in the delivery list. */
void updateDeliveryList(Parcel p) {
    Node *curr = head;
    while (curr != NULL) {
        if (curr->data.trackingId == p.trackingId) {
            curr->data = p;
            return;
        }
        curr = curr->next;
    }
}

/* Adds a parcel at the beginning of the list. */
void insertAtBeginning(Parcel p) {
    Node *newNode = createNode(p);
    if (newNode == NULL) {
        return;
    }
    newNode->next = head;
    head = newNode;
    printf("  Parcel %d added at the beginning of the delivery list.\n", p.trackingId);
}

/* Adds a parcel at the end of the list. */
void insertAtEnd(Parcel p) {
    Node *newNode = createNode(p);
    Node *curr;

    if (newNode == NULL) {
        return;
    }
    if (head == NULL) {
        head = newNode;
    } else {
        curr = head;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
    printf("  Parcel %d added at the end of the delivery list.\n", p.trackingId);
}

/* Checks the register before adding to the delivery list. */
void addDeliveryMenu(int atEnd) {
    int id = readInt("  Tracking ID to dispatch for delivery: ", 100, 99999);
    int idx = findIndexById(id);

    if (idx == -1) {
        printf("  Parcel %d not found in the register.\n", id);
        return;
    }
    if (existsInDeliveryList(id)) {
        printf("  Parcel %d is already in the delivery list.\n", id);
        return;
    }
    if (atEnd) {
        insertAtEnd(reg[idx]);
    } else {
        insertAtBeginning(reg[idx]);
    }
}

/* Deletes a parcel node by tracking ID. */
void deleteFromDeliveryList(int trackingId) {
    Node *temp = head;
    Node *prev = NULL;

    if (head == NULL) {
        printf("  The delivery list is empty.\n");
        return;
    }
    if (head->data.trackingId == trackingId) {
        head = head->next;
        free(temp);
        printf("  Parcel %d delivered and removed from the list.\n", trackingId);
        return;
    }
    while (temp != NULL && temp->data.trackingId != trackingId) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("  Parcel %d is not in the delivery list.\n", trackingId);
        return;
    }
    prev->next = temp->next;
    free(temp);
    printf("  Parcel %d delivered and removed from the list.\n", trackingId);
}

/* Displays the delivery list and node count. */
void displayDeliveryList(void) {
    Node *curr = head;
    int nodeCount = 0;

    if (head == NULL) {
        printf("  The delivery list is empty.\n");
        return;
    }
    printTableHeader();
    while (curr != NULL) {
        printParcelRow(&curr->data);
        nodeCount++;
        curr = curr->next;
    }
    printf("  Parcels out for delivery (nodes): %d\n", nodeCount);
}

/* Frees all linked-list nodes. */
void freeDeliveryList(void) {
    Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

/* Sub-menu for Q2 Singly Linked List delivery operations. */
void listMenu(void) {
    int choice;
    do {
        printf("\n--- Q2 Parcels Out for Delivery (Singly Linked List) ---\n");
        printf("  1. Add parcel at beginning\n");
        printf("  2. Add parcel at end\n");
        printf("  3. Confirm delivery (delete by tracking ID)\n");
        printf("  4. Display delivery list\n");
        printf("  0. Back to main menu\n");
        choice = readInt("  Choice: ", 0, 4);

        switch (choice) {
            case 1: addDeliveryMenu(0); break;
            case 2: addDeliveryMenu(1); break;
            case 3:
                deleteFromDeliveryList(readInt("  Tracking ID delivered: ", 100, 99999));
                break;
            case 4: displayDeliveryList(); break;
        }
    } while (choice != 0);
}

/* ============================================================================
   Q3: DISPATCH COUNTER QUEUE (CIRCULAR QUEUE - FIFO)
   ============================================================================ */

/* Checks whether a parcel has a waiting queue request. */
int existsInQueue(int trackingId) {
    int i, idx;
    for (i = 0; i < dispatchQueue.count; i++) {
        idx = (dispatchQueue.front + i) % MAX_QUEUE;
        if (dispatchQueue.items[idx].trackingId == trackingId) {
            return 1;
        }
    }
    return 0;
}

/* Initializes the queue. */
void initQueue(CircularQueue *q) {
    q->front = 0;
    q->rear  = -1;
    q->count = 0;
}

/* Adds a request to the rear of the queue. */
int enqueue(CircularQueue *q, DispatchRequest req) {
    if (q->count == MAX_QUEUE) {
        printf("  Queue overflow: dispatch counter queue is full.\n");
        return 0;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE;
    q->items[q->rear] = req;
    q->count++;
    printf("  Token %d issued for parcel %d (%s).\n",
           req.tokenNo, req.trackingId, req.serviceType);
    return 1;
}

/* Removes the oldest request from the front. */
int dequeue(CircularQueue *q, DispatchRequest *req) {
    if (q->count == 0) {
        printf("  Queue is empty: no dispatch requests waiting.\n");
        return 0;
    }
    *req = q->items[q->front];
    q->front = (q->front + 1) % MAX_QUEUE;
    q->count--;
    return 1;
}

/* Displays waiting requests in FIFO order. */
void displayQueue(const CircularQueue *q) {
    int i, idx;
    if (q->count == 0) {
        printf("  Queue is empty: no dispatch requests waiting.\n");
        return;
    }
    printf("  Pending dispatch requests (front -> rear):\n");
    for (i = 0; i < q->count; i++) {
        idx = (q->front + i) % MAX_QUEUE;
        printf("    %d. Token %-3d | Parcel %-6d | %s\n",
               i + 1, q->items[idx].tokenNo,
               q->items[idx].trackingId, q->items[idx].serviceType);
    }
}

/* Sub-menu for Q3 Circular Queue dispatch operations. */
void queueMenu(void) {
    int choice;
    DispatchRequest req;

    do {
        printf("\n--- Q3 Dispatch Counter Queue (Circular Queue - FIFO) ---\n");
        printf("  1. Issue dispatch token (ENQUEUE)\n");
        printf("  2. Process next request (DEQUEUE)\n");
        printf("  3. Display pending requests\n");
        printf("  0. Back to main menu\n");
        choice = readInt("  Choice: ", 0, 3);

        if (choice == 1) {
            if (dispatchQueue.count == MAX_QUEUE) {
                printf("  Queue overflow: dispatch counter queue is full.\n");
                continue;
            }
            req.trackingId = readInt("  Parcel tracking ID (100-99999): ", 100, 99999);
            if (findIndexById(req.trackingId) == -1) {
                printf("  Parcel %d not found in the register.\n", req.trackingId);
                continue;
            }
            readText("  Service type (Express / Standard / Same-Day): ",
                     req.serviceType, SERV_LEN);
            req.tokenNo = nextToken;
            if (enqueue(&dispatchQueue, req)) {
                nextToken++;
            }
        } else if (choice == 2) {
            if (dequeue(&dispatchQueue, &req)) {
                printf("  Now dispatching Token %d: Parcel %d (%s).\n",
                       req.tokenNo, req.trackingId, req.serviceType);
            }
        } else if (choice == 3) {
            displayQueue(&dispatchQueue);
        }
    } while (choice != 0);
}

/* ============================================================================
   Q4: SEARCHING AND SORTING ALGORITHMS
   ============================================================================ */

/* Searches the register from beginning to end. */
int linearSearch(int key) {
    int i;
    for (i = 0; i < parcelCount; i++) {
        if (reg[i].trackingId == key) {
            return i;
        }
    }
    return -1;
}

/* Sorts parcels by tracking ID. */
void sortByTrackingId(void) {
    int i, j, swapped;
    Parcel temp;

    for (i = 0; i < parcelCount - 1; i++) {
        swapped = 0;
        for (j = 0; j < parcelCount - 1 - i; j++) {
            if (reg[j].trackingId > reg[j + 1].trackingId) {
                temp = reg[j];
                reg[j] = reg[j + 1];
                reg[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

/* Searches the sorted register using binary search. */
int binarySearch(int key) {
    int low = 0;
    int high = parcelCount - 1;
    int mid;

    while (low <= high) {
        mid = (low + high) / 2;
        if (reg[mid].trackingId == key) {
            return mid;
        } else if (reg[mid].trackingId < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

/* Sorts parcels by delivery fee. */
void bubbleSortByFee(int ascending) {
    int i, j, swapped, outOfOrder;
    Parcel temp;

    for (i = 0; i < parcelCount - 1; i++) {
        swapped = 0;
        for (j = 0; j < parcelCount - 1 - i; j++) {
            outOfOrder = ascending ? (reg[j].deliveryFee > reg[j + 1].deliveryFee)
                                   : (reg[j].deliveryFee < reg[j + 1].deliveryFee);
            if (outOfOrder) {
                temp = reg[j];
                reg[j] = reg[j + 1];
                reg[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

/* Sub-menu for Q4 Linear Search, Binary Search, and Bubble Sort. */
void searchSortMenu(void) {
    int choice, key, pos, order;

    do {
        printf("\n--- Q4 Searching and Sorting ---\n");
        printf("  1. Linear search by tracking ID\n");
        printf("  2. Binary search by tracking ID\n");
        printf("  3. Bubble sort by delivery fee\n");
        printf("  0. Back to main menu\n");
        choice = readInt("  Choice: ", 0, 3);

        if (choice == 1) {
            key = readInt("  Tracking ID to find: ", 100, 99999);
            pos = linearSearch(key);
            if (pos == -1) {
                printf("  Parcel %d not found.\n", key);
            } else {
                printf("  Found at position %d (index %d):\n", pos + 1, pos);
                printTableHeader();
                printParcelRow(&reg[pos]);
            }
        } else if (choice == 2) {
            sortByTrackingId();
            printf("  Register sorted by tracking ID (required for binary search).\n");
            key = readInt("  Tracking ID to find: ", 100, 99999);
            pos = binarySearch(key);
            if (pos == -1) {
                printf("  Parcel %d not found.\n", key);
            } else {
                printf("  Found at index %d (position %d):\n", pos, pos + 1);
                printTableHeader();
                printParcelRow(&reg[pos]);
            }
        } else if (choice == 3) {
            order = readInt("  Sort order (1 = ascending, 2 = descending): ", 1, 2);
            printf("\n  BEFORE sorting:\n");
            displayRecords();
            bubbleSortByFee(order == 1);
            printf("\n  AFTER sorting by delivery fee (%s):\n",
                   order == 1 ? "ascending" : "descending");
            displayRecords();
        }
    } while (choice != 0);
}

/* ============================================================================
   Q5: MODIFICATION HISTORY AND UNDO (STACK - LIFO)
   ============================================================================ */

/* Undoes the most recent update or deletion. */
void undoLast(void) {
    StackEntry entry;
    int idx;

    if (top == -1) {
        printf("  Nothing to undo.\n");
        return;
    }

    /* Keep the entry on the stack until its undo operation succeeds. */
    entry = history[top];
    if (strcmp(entry.operation, "UPDATE") == 0) {
        idx = findIndexById(entry.oldState.trackingId);
        if (idx == -1) {
            printf("  Parcel %d no longer exists in register; undo not completed.\n",
                   entry.oldState.trackingId);
            return;
        }
        reg[idx] = entry.oldState;
        updateDeliveryList(entry.oldState);
        pop(&entry);
        printf("  Undo successful: parcel %d restored to its previous details.\n",
               entry.oldState.trackingId);
    } else if (strcmp(entry.operation, "DELETE") == 0) {
        if (insertRecord(entry.oldState)) {
            pop(&entry);
            printf("  Undo successful: deleted parcel %d restored.\n",
                   entry.oldState.trackingId);
        } else {
            printf("  Undo not completed. The history entry is still available.\n");
        }
    }
}

/* Displays history from newest to oldest. */
void displayHistory(void) {
    int i;
    if (top == -1) {
        printf("  No modification history.\n");
        return;
    }
    printf("  Modification history (top = most recent):\n");
    for (i = top; i >= 0; i--) {
        printf("    [%d] %-6s | Parcel %-6d | %-18s -> %-13s | Fee %.0f RWF\n",
               i, history[i].operation, history[i].oldState.trackingId,
               history[i].oldState.senderName, history[i].oldState.destination,
               history[i].oldState.deliveryFee);
    }
}

/* Sub-menu for Q5 Stack History and Undo operations. */
void stackMenu(void) {
    int choice;
    do {
        printf("\n--- Q5 Modification History and Undo (Stack - LIFO) ---\n");
        printf("  1. Undo last change\n");
        printf("  2. Display modification history\n");
        printf("  0. Back to main menu\n");
        choice = readInt("  Choice: ", 0, 2);

        if (choice == 1) {
            undoLast();
        } else if (choice == 2) {
            displayHistory();
        }
    } while (choice != 0);
}

/* Main Entry Point */
int main(void) {
    int choice;

    initQueue(&dispatchQueue);
    loadSampleData();

    printf("==============================================================\n");
    printf("   COURIER PARCEL DELIVERY SYSTEM (Integrated practice | Project #19)\n");
    printf("==============================================================\n");
    printf("(%d sample parcels loaded)\n", parcelCount);

    do {
        printf("\n======================= MAIN MENU =======================\n");
        printf("  1. Parcel Register (Array)\n");
        printf("  2. Parcels Out for Delivery (Singly Linked List)\n");
        printf("  3. Dispatch Counter Queue (Circular Queue - FIFO)\n");
        printf("  4. Search and Sort\n");
        printf("  5. Modification History and Undo (Stack - LIFO)\n");
        printf("  0. Exit\n");
        printf("=========================================================\n");
        choice = readInt("Enter your choice: ", 0, 5);

        switch (choice) {
            case 1: arrayMenu();      break;
            case 2: listMenu();       break;
            case 3: queueMenu();      break;
            case 4: searchSortMenu(); break;
            case 5: stackMenu();      break;
        }
    } while (choice != 0);

    freeDeliveryList();
    printf("All memory released. Goodbye.\n");
    return 0;
}
