/*
   Student Name: Ishimwe Yves Julio
   Project No.: 19
   System Title: Courier Parcel Delivery System
   Exam Question: 3 - Searching and Sorting Algorithms
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PARCELS 50
#define MAX_QUEUE    5
#define MAX_STACK   20
#define NAME_LEN    40
#define DEST_LEN    30
#define SERV_LEN    30
#define OP_LEN      10

typedef struct {
    int   trackingId;
    char  senderName[NAME_LEN];
    char  receiverName[NAME_LEN];
    char  destination[DEST_LEN];
    float weightKg;
    float deliveryFee;
} Parcel;

Parcel reg[MAX_PARCELS];
int parcelCount = 0;

int readLine(char *buf, int size);
int readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, int allowZero);
void readText(const char *prompt, char *buf, int size);
void readParcelDetails(Parcel *p);
void printTableHeader(void);
void printParcelRow(const Parcel *p);
int findIndexById(int trackingId);
int insertRecord(Parcel p);
void insertRecordMenu(void);
void displayRecords(void);
void updateRecord(void);
void deleteRecord(void);
void loadSampleData(void);
void arrayMenu(void);
int linearSearch(int key);
void sortByTrackingId(void);
int binarySearch(int key);
void bubbleSortByFee(int ascending);
void searchSortMenu(void);

int readLine(char *buf, int size) {
    size_t len;
    int ch;

    if (fgets(buf, size, stdin) == NULL) {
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
    printf("  Enter new details for parcel %d:\n", id);
    readParcelDetails(&reg[idx]);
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
            printf("\n  BEFORE sorting by tracking ID:\n");
            displayRecords();
            sortByTrackingId();
            printf("\n  AFTER sorting by tracking ID (required for binary search):\n");
            displayRecords();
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


int main(void) {
    int choice;
    loadSampleData();
    printf("\nCOURIER PARCEL DELIVERY SYSTEM - Question 3\n");
    printf("%d sample parcels loaded.\n", parcelCount);
    do {
        printf("\n--- MAIN MENU ---\n");
        printf("  1. Search and sort\n  2. Manage array records\n  0. Exit\n");
        choice = readInt("Choice: ", 0, 2);
        if (choice == 1) searchSortMenu();
        else if (choice == 2) arrayMenu();
    } while (choice != 0);
    printf("Goodbye.\n");
    return 0;
}
