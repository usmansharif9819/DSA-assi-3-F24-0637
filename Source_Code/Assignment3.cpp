#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

// DSA Assignment 3 - Pharmacy Service Counter Management System
// Student: Usman Sharif | Roll No: F24-0637
// Required data structures are implemented manually (no STL containers).

const int RR = 37;
const int T = 3;
const int U = 7;
const int N = 8 + (RR % 5); // 10 records

struct Record {
    int id;
    string name;
    string details;
    int priority;
};

void showBanner() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    cout << "========================================================\n";
    cout << "             DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                    ASSIGNMENT 3\n\n";
    cout << "Student Name : Usman Sharif\n";
    cout << "Roll Number  : F24-0637\n";
    cout << "Date         : " << put_time(ltm, "%d-%m-%Y") << "\n";
    cout << "Time         : " << put_time(ltm, "%H:%M:%S") << "\n";
    cout << "========================================================\n\n";
}

void printRecord(const Record &r) {
    cout << "[ID: " << r.id << ", Name: " << r.name
         << ", Details: " << r.details
         << ", Priority: " << r.priority << "]";
}

void generateRecords(Record records[]) {
    string names[N] = {
        "Usman Sharif", "Ali Raza", "Ahmed Khan", "Hassan Ali",
        "Bilal Ahmad", "Hamza Noor", "Ayesha Malik", "Zain Abbas",
        "Sara Iqbal", "Umar Farooq"
    };
    string details[N] = {
        "Prescription: pain relief", "Prescription: allergy medicine",
        "Prescription: vitamin supplement", "Prescription: cough syrup",
        "Prescription: eye drops", "Prescription: skin cream",
        "Prescription: fever medicine", "Prescription: antibiotics",
        "Prescription: diabetes supplies", "Prescription: blood pressure medicine"
    };

    for (int k = 1; k <= N; k++) {
        records[k-1].id = RR * 100 + k;
        records[k-1].name = names[k-1];
        records[k-1].details = details[k-1];
        records[k-1].priority = ((k * (U + 2) + T) % 3) + 1;
    }
}

void printRecords(Record a[], int size) {
    for (int i = 0; i < size; i++) {
        printRecord(a[i]);
        cout << "\n";
    }
}

// ---------------- PART 1: QUEUE USING SINGLY LINKED LIST ----------------
struct QNode {
    Record data;
    QNode *next;
    QNode(Record r) : data(r), next(NULL) {}
};

class LinkedQueue {
    QNode *frontNode, *rearNode;
    int count;
public:
    LinkedQueue() : frontNode(NULL), rearNode(NULL), count(0) {}
    bool isEmpty() const { return frontNode == NULL; }
    void enqueue(Record r) {
        QNode *n = new QNode(r);
        if (isEmpty()) frontNode = rearNode = n;
        else { rearNode->next = n; rearNode = n; }
        count++;
    }
    bool dequeue(Record &removed) {
        if (isEmpty()) return false;
        QNode *temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;
        if (frontNode == NULL) rearNode = NULL;
        delete temp;
        count--;
        return true;
    }
    bool front(Record &r) const {
        if (isEmpty()) return false;
        r = frontNode->data;
        return true;
    }
    bool rear(Record &r) const {
        if (isEmpty()) return false;
        r = rearNode->data;
        return true;
    }
    int size() const { return count; }
    void display() const {
        if (isEmpty()) { cout << "Queue is empty.\n"; return; }
        QNode *p = frontNode;
        while (p) { printRecord(p->data); cout << "\n"; p = p->next; }
    }
    ~LinkedQueue() {
        Record temp;
        while (dequeue(temp)) {}
    }
};

void queuePart(Record records[]) {
    cout << "\n========== PART 1: QUEUE USING LINKED LIST ==========\n";
    LinkedQueue q;
    for (int i = 0; i < N; i++) q.enqueue(records[i]);
    cout << "\nQueue after inserting all " << N << " records (FIFO):\n";
    q.display();

    cout << "\nDequeue first three records:\n";
    for (int i = 0; i < 3; i++) {
        Record removed, f, r;
        if (q.dequeue(removed)) {
            cout << "\nDequeued: "; printRecord(removed); cout << "\n";
            if (q.front(f) && q.rear(r)) {
                cout << "Current front: "; printRecord(f); cout << "\n";
                cout << "Current rear : "; printRecord(r); cout << "\n";
            }
            cout << "Current queue size: " << q.size() << "\n";
        }
    }
    cout << "\nRemoving remaining records to demonstrate empty queue:\n";
    Record removed;
    while (q.dequeue(removed)) {
        cout << "Dequeued record ID: " << removed.id << "\n";
    }
    cout << "Queue empty? " << (q.isEmpty() ? "Yes" : "No") << "\n";
    if (!q.dequeue(removed)) cout << "Dequeue attempt on empty queue: Not possible (underflow).\n";
}

// ---------------- PART 2: PRIORITY QUEUE USING SORTED LINKED LIST ----------------
struct PNode {
    Record data;
    PNode *next;
    PNode(Record r) : data(r), next(NULL) {}
};

class PriorityQueue {
    PNode *head;
public:
    PriorityQueue() : head(NULL) {}
    void insert(Record r) {
        PNode *n = new PNode(r);
        // Insert after existing equal priorities to preserve arrival order (stable).
        if (head == NULL || r.priority < head->data.priority) {
            n->next = head; head = n; return;
        }
        PNode *p = head;
        while (p->next != NULL && p->next->data.priority <= r.priority)
            p = p->next;
        n->next = p->next;
        p->next = n;
    }
    bool remove(Record &r) {
        if (!head) return false;
        PNode *temp = head;
        r = temp->data;
        head = head->next;
        delete temp;
        return true;
    }
    void display() const {
        if (!head) { cout << "Priority queue is empty.\n"; return; }
        PNode *p = head;
        while (p) { printRecord(p->data); cout << "\n"; p = p->next; }
    }
    ~PriorityQueue() { Record r; while (remove(r)) {} }
};

void priorityPart(Record records[]) {
    cout << "\n========== PART 2: PRIORITY QUEUE ==========\n";
    PriorityQueue pq;
    for (int i = 0; i < N; i++) {
        cout << "\nInserting record " << records[i].id << " (priority "
             << records[i].priority << ")\n";
        pq.insert(records[i]);
        cout << "Priority queue after insertion:\n";
        pq.display();
    }
    cout << "\nServing order:\n";
    Record r;
    int position = 1;
    while (pq.remove(r)) {
        cout << position++ << ". ";
        printRecord(r);
        cout << "\n";
    }
    cout << "All priority records served.\n";
}

// ---------------- PART 3: DEQUE USING DOUBLY LINKED LIST ----------------
struct DNode {
    Record data;
    DNode *prev, *next;
    DNode(Record r) : data(r), prev(NULL), next(NULL) {}
};

class Deque {
    DNode *frontNode, *rearNode;
public:
    Deque() : frontNode(NULL), rearNode(NULL) {}
    bool isEmpty() const { return frontNode == NULL; }
    void insertFront(Record r) {
        DNode *n = new DNode(r);
        if (isEmpty()) frontNode = rearNode = n;
        else { n->next = frontNode; frontNode->prev = n; frontNode = n; }
    }
    void insertRear(Record r) {
        DNode *n = new DNode(r);
        if (isEmpty()) frontNode = rearNode = n;
        else { n->prev = rearNode; rearNode->next = n; rearNode = n; }
    }
    bool deleteFront(Record &r) {
        if (isEmpty()) return false;
        DNode *temp = frontNode; r = temp->data;
        frontNode = frontNode->next;
        if (frontNode) frontNode->prev = NULL; else rearNode = NULL;
        delete temp; return true;
    }
    bool deleteRear(Record &r) {
        if (isEmpty()) return false;
        DNode *temp = rearNode; r = temp->data;
        rearNode = rearNode->prev;
        if (rearNode) rearNode->next = NULL; else frontNode = NULL;
        delete temp; return true;
    }
    void display() const {
        if (isEmpty()) { cout << "Deque is empty.\n"; return; }
        DNode *p = frontNode;
        cout << "FRONT -> ";
        while (p) { cout << p->data.id; if (p->next) cout << " <-> "; p = p->next; }
        cout << " <- REAR\n";
    }
    ~Deque() { Record r; while (deleteFront(r)) {} }
};

void dequePart(Record records[]) {
    cout << "\n========== PART 3: DEQUE USING DOUBLY LINKED LIST ==========\n";
    Deque d;
    for (int i = 0; i < N; i++) {
        d.insertRear(records[i]);
        cout << "Inserted at rear: " << records[i].id << "\n";
        d.display();
    }
    Record vip = {RR * 100 + 99, "VIP Customer", "Urgent prescription service", 1};
    cout << "\nInsert VIP record at front:\n";
    d.insertFront(vip); d.display();

    Record removed;
    cout << "\nDelete most recently arrived original record from rear:\n";
    if (d.deleteRear(removed)) { cout << "Deleted: "; printRecord(removed); cout << "\n"; }
    d.display();

    Record extra = {3898, "Deque Front Test", "Demonstration record", 2};
    cout << "\nDemonstrate insertion at rear:\n";
    d.insertRear(extra); d.display();
    cout << "Demonstrate deletion from front:\n";
    if (d.deleteFront(removed)) { cout << "Deleted: "; printRecord(removed); cout << "\n"; }
    d.display();
}

// ---------------- PART 4: LINEAR AND BINARY SEARCH ----------------
void bubbleSortByID(Record a[], int size) {
    for (int i = 0; i < size - 1; i++)
        for (int j = 0; j < size - i - 1; j++)
            if (a[j].id > a[j+1].id) {
                Record temp = a[j]; a[j] = a[j+1]; a[j+1] = temp;
            }
}

int linearSearch(Record a[], int size, int target, int &comparisons) {
    comparisons = 0;
    for (int i = 0; i < size; i++) {
        comparisons++;
        if (a[i].id == target) return i;
    }
    return -1;
}

int binarySearch(Record a[], int size, int target, int &comparisons) {
    int low = 0, high = size - 1;
    comparisons = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisons++;
        cout << "low=" << low << ", mid=" << mid << ", high=" << high
             << " | IDs: " << a[low].id << ", " << a[mid].id
             << ", " << a[high].id << "\n";
        if (a[mid].id == target) return mid;
        if (target < a[mid].id) high = mid - 1;
        else low = mid + 1;
    }
    return -1;
}

void searchPart(Record records[]) {
    cout << "\n========== PART 4: SEARCHING ==========\n";
    Record a[N];
    for (int i = 0; i < N; i++) a[i] = records[i];
    int existingID = RR * 100 + ((RR % N) + 1);
    int missingID = RR * 100;
    int comparisons, result;

    cout << "\nA. LINEAR SEARCH (original unsorted array)\n";
    int targets[2] = {existingID, missingID};
    for (int t = 0; t < 2; t++) {
        result = linearSearch(a, N, targets[t], comparisons);
        cout << "Search ID " << targets[t] << ": "
             << (result >= 0 ? "FOUND" : "NOT FOUND")
             << " | Comparisons: " << comparisons << "\n";
    }

    cout << "\nSorting array in ascending ID order using bubble sort:\n";
    bubbleSortByID(a, N);
    for (int i = 0; i < N; i++) cout << a[i].id << " ";
    cout << "\n\nB. BINARY SEARCH (sorted array only)\n";
    for (int t = 0; t < 2; t++) {
        cout << "\nSearching ID " << targets[t] << ":\n";
        result = binarySearch(a, N, targets[t], comparisons);
        cout << (result >= 0 ? "FOUND" : "NOT FOUND")
             << " | Comparisons: " << comparisons << "\n";
    }
}

int main() {
    showBanner();
    cout << "Assigned System: Pharmacy Service Counter Management System\n";
    cout << "Personalized Parameters: RR=" << RR << ", T=" << T
         << ", U=" << U << ", N=" << N << "\n";
    cout << "VIP ID: 3799 | Existing Search ID: 3708 | Missing Search ID: 3700\n";
    cout << "Priority formula: ((k * (U + 2) + T) mod 3) + 1\n";
    cout << "For U=7 and T=3, every original record has priority 1.\n";

    Record records[N];
    generateRecords(records);
    cout << "\nGenerated Pharmacy Records:\n";
    printRecords(records, N);

    queuePart(records);
    priorityPart(records);
    dequePart(records);
    searchPart(records);

    cout << "\n========== END OF ASSIGNMENT 3 DEMONSTRATION ==========\n";
    cout << "All five practical components have been demonstrated.\n";
    return 0;
}
