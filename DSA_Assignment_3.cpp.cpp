#include <iostream>
#include <string>
using namespace std;

// DSA Assignment 3 - all four parts combined
// Student: Usman Sharif | Roll: F24-0637

namespace Part1 {
const int RR = 37, T = 3, U = 7, N = 8 + (RR % 5);

struct Record {
    int id;
    string name, detail;
    int priority;
};

Record makeRecord(int k) {
    const string names[N] = {"Usman Sharif","Ali Raza","Ahmed Khan","Hassan Ali",
        "Bilal Ahmad","Hamza Noor","Ayesha Malik","Zain Abbas","Sara Iqbal","Umar Farooq"};
    const string details[N] = {"Pain relief prescription","Allergy medicine","Vitamin supplement",
        "Cough syrup","Eye drops","Skin cream","Fever medicine","Antibiotics",
        "Diabetes supplies","Blood pressure medicine"};
    Record r;
    r.id = 3701 + k;
    r.name = names[k];
    r.detail = details[k];
    r.priority = ((k * (U + 2) + T) % 3) + 1;
    return r;
}

void show(const Record& r) {
    cout << "ID: " << r.id << " | Name: " << r.name
         << " | Detail: " << r.detail << " | Priority: " << r.priority << '\n';
}

class Queue {
    struct Node {
        Record data;
        Node* next;
        Node(const Record& r) : data(r), next(nullptr) {}
    };
    Node* frontNode;
    Node* rearNode;
    int count;
public:
    Queue() : frontNode(nullptr), rearNode(nullptr), count(0) {}
    bool isEmpty() const { return frontNode == nullptr; }
    void enqueue(const Record& r) {
        Node* n = new Node(r);
        if (isEmpty()) frontNode = rearNode = n;
        else { rearNode->next = n; rearNode = n; }
        ++count;
    }
    bool dequeue(Record& removed) {
        if (isEmpty()) return false;
        Node* temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;
        if (!frontNode) rearNode = nullptr;
        delete temp;
        --count;
        return true;
    }
    bool front(Record& r) const {
        if (isEmpty()) return false;
        r = frontNode->data;
        return true;
    }
    void display() const {
        Node* p = frontNode;
        while (p) { show(p->data); p = p->next; }
    }
    int size() const { return count; }
    ~Queue() {
        Record r;
        while (dequeue(r)) {}
    }
};

void run() {
    cout << "PART 1: QUEUE USING SINGLY LINKED LIST\n"
         << "Roll: F24-0637 | RR=37 | N=" << N << "\n\n";
    Queue q;
    for (int i=0;i<N;++i) q.enqueue(makeRecord(i));
    cout << "All records in FIFO order:\n";
    q.display();

    cout << "\nDequeue first three records:\n";
    Record r;
    for (int i=0;i<3;++i) {
        if (q.dequeue(r)) { cout << "Removed: "; show(r); }
    }
    cout << "Current front: ";
    if (q.front(r)) show(r);
    cout << "Current size: " << q.size() << '\n';

    cout << "\nRemoving remaining records:\n";
    while (q.dequeue(r)) cout << "Removed ID: " << r.id << '\n';
    cout << "Queue empty? " << (q.isEmpty() ? "Yes" : "No") << '\n';
    cout << "Testing dequeue on empty queue: ";
    cout << (q.dequeue(r) ? "Success" : "Underflow - cannot dequeue") << '\n';
    return;
}
} // namespace Part1

namespace Part2 {
const int RR=37, T=3, U=7, N=8+(RR%5);

struct Record {
    int id;
    string name, detail;
    int priority;
};

Record makeRecord(int k) {
    const string names[N]={"Usman Sharif","Ali Raza","Ahmed Khan","Hassan Ali",
        "Bilal Ahmad","Hamza Noor","Ayesha Malik","Zain Abbas","Sara Iqbal","Umar Farooq"};
    const string details[N]={"Pain relief prescription","Allergy medicine","Vitamin supplement",
        "Cough syrup","Eye drops","Skin cream","Fever medicine","Antibiotics",
        "Diabetes supplies","Blood pressure medicine"};
    return {3701+k,names[k],details[k],((k*(U+2)+T)%3)+1};
}

void show(const Record& r) {
    cout << "ID: " << r.id << " | Name: " << r.name
         << " | Priority: " << r.priority << " | " << r.detail << '\n';
}

class PriorityQueue {
    struct Node {
        Record data;
        Node* next;
        Node(const Record& r):data(r),next(nullptr){}
    };
    Node* head;
public:
    PriorityQueue():head(nullptr){}
    // Lower priority number means higher priority.
    // Insert after equal priorities to preserve arrival order (stable queue).
    void insert(const Record& r) {
        Node* n=new Node(r);
        if (!head || r.priority < head->data.priority) {
            n->next=head; head=n; return;
        }
        Node* p=head;
        while (p->next && p->next->data.priority <= r.priority) p=p->next;
        n->next=p->next; p->next=n;
    }
    bool serve(Record& r) {
        if (!head) return false;
        Node* temp=head; r=temp->data; head=head->next;
        delete temp; return true;
    }
    void display() const {
        if (!head) { cout << "Priority queue is empty.\n"; return; }
        for (Node* p=head;p;p=p->next) show(p->data);
    }
    bool isEmpty() const { return head==nullptr; }
    ~PriorityQueue() { Record r; while (serve(r)) {} }
};

void run() {
    cout << "PART 2: PRIORITY QUEUE USING SORTED LINKED LIST\n"
         << "Roll: F24-0637 | Priority(k)=((k*9+3) mod 3)+1\n\n";
    PriorityQueue pq;
    for (int i=0;i<N;++i) pq.insert(makeRecord(i));
    cout << "Priority queue after inserting all records:\n";
    pq.display();
    cout << "\nServing order:\n";
    Record r;
    while (pq.serve(r)) { cout << "Served: "; show(r); }
    cout << "Queue empty? " << (pq.isEmpty()?"Yes":"No") << '\n';
    return;
}
} // namespace Part2

namespace Part3 {
const int RR=37, T=3, U=7, N=8+(RR%5);

struct Record {
    int id;
    string name, detail;
    int priority;
};

Record makeRecord(int k) {
    const string names[N]={"Usman Sharif","Ali Raza","Ahmed Khan","Hassan Ali",
        "Bilal Ahmad","Hamza Noor","Ayesha Malik","Zain Abbas","Sara Iqbal","Umar Farooq"};
    const string details[N]={"Pain relief prescription","Allergy medicine","Vitamin supplement",
        "Cough syrup","Eye drops","Skin cream","Fever medicine","Antibiotics",
        "Diabetes supplies","Blood pressure medicine"};
    return {3701+k,names[k],details[k],((k*(U+2)+T)%3)+1};
}

class Deque {
    struct Node {
        Record data;
        Node *prev,*next;
        Node(const Record& r):data(r),prev(nullptr),next(nullptr){}
    };
    Node *frontNode,*rearNode;
public:
    Deque():frontNode(nullptr),rearNode(nullptr){}
    bool isEmpty() const { return frontNode==nullptr; }
    void insertFront(const Record& r) {
        Node* n=new Node(r);
        if (isEmpty()) frontNode=rearNode=n;
        else { n->next=frontNode; frontNode->prev=n; frontNode=n; }
    }
    void insertRear(const Record& r) {
        Node* n=new Node(r);
        if (isEmpty()) frontNode=rearNode=n;
        else { n->prev=rearNode; rearNode->next=n; rearNode=n; }
    }
    bool deleteFront(Record& r) {
        if (isEmpty()) return false;
        Node* temp=frontNode; r=temp->data; frontNode=frontNode->next;
        if (frontNode) frontNode->prev=nullptr; else rearNode=nullptr;
        delete temp; return true;
    }
    bool deleteRear(Record& r) {
        if (isEmpty()) return false;
        Node* temp=rearNode; r=temp->data; rearNode=rearNode->prev;
        if (rearNode) rearNode->next=nullptr; else frontNode=nullptr;
        delete temp; return true;
    }
    void displayForward() const {
        cout << "FRONT <-> ";
        for (Node* p=frontNode;p;p=p->next) cout << p->data.id << " <-> ";
        cout << "REAR\n";
    }
    void displayBackward() const {
        cout << "REAR <-> ";
        for (Node* p=rearNode;p;p=p->prev) cout << p->data.id << " <-> ";
        cout << "FRONT\n";
    }
    ~Deque() { Record r; while(deleteFront(r)) {} }
};

void run() {
    cout << "PART 3: DEQUE USING DOUBLY LINKED LIST\n"
         << "Roll: F24-0637 | N=" << N << "\n\n";
    Deque dq;
    for (int i=0;i<N;++i) {
        dq.insertRear(makeRecord(i));
        cout << "Inserted at rear: " << 3701+i << '\n';
    }
    cout << "\nDeque after original insertions:\n";
    dq.displayForward();

    Record vip={3799,"VIP Customer","Urgent prescription service",1};
    dq.insertFront(vip);
    cout << "\nInserted VIP record 3799 at front:\n";
    dq.displayForward();

    Record removed;
    if (dq.deleteRear(removed))
        cout << "\nDeleted from rear: " << removed.id << '\n';
    dq.displayForward();

    Record extra={3711,"Walk-in Customer","Additional pharmacy request",2};
    dq.insertRear(extra);
    cout << "\nInserted record 3711 at rear:\n";
    dq.displayForward();

    if (dq.deleteFront(removed))
        cout << "\nDeleted from front: " << removed.id << '\n';
    cout << "Final forward display:\n";
    dq.displayForward();
    cout << "Final backward display:\n";
    dq.displayBackward();
    return;
}
} // namespace Part3

namespace Part4 {
const int RR=37, T=3, U=7, N=8+(RR%5);

struct Record {
    int id;
    string name, detail;
    int priority;
};

Record makeRecord(int k) {
    const string names[N]={"Usman Sharif","Ali Raza","Ahmed Khan","Hassan Ali",
        "Bilal Ahmad","Hamza Noor","Ayesha Malik","Zain Abbas","Sara Iqbal","Umar Farooq"};
    const string details[N]={"Pain relief prescription","Allergy medicine","Vitamin supplement",
        "Cough syrup","Eye drops","Skin cream","Fever medicine","Antibiotics",
        "Diabetes supplies","Blood pressure medicine"};
    return {3701+k,names[k],details[k],((k*(U+2)+T)%3)+1};
}

void bubbleSort(Record a[], int n) {
    for (int i=0;i<n-1;++i)
        for (int j=0;j<n-i-1;++j)
            if (a[j].id>a[j+1].id) {
                Record temp=a[j]; a[j]=a[j+1]; a[j+1]=temp;
            }
}

int linearSearch(const Record a[], int n, int target, int& comparisons) {
    comparisons=0;
    for (int i=0;i<n;++i) {
        ++comparisons;
        if (a[i].id==target) return i;
    }
    return -1;
}

int binarySearch(const Record a[], int n, int target, int& comparisons) {
    int low=0, high=n-1;
    comparisons=0;
    while (low<=high) {
        int mid=low+(high-low)/2;
        ++comparisons;
        if (a[mid].id==target) return mid;
        if (a[mid].id<target) low=mid+1;
        else high=mid-1;
    }
    return -1;
}

void run() {
    Record records[N], sorted[N];
    for (int i=0;i<N;++i) records[i]=sorted[i]=makeRecord(i);

    cout << "PART 4: LINEAR SEARCH AND BINARY SEARCH\n"
         << "Roll: F24-0637 | N=" << N << "\n\n";
    cout << "Original unsorted array: ";
    for (int i=0;i<N;++i) cout << records[i].id << ' ';
    cout << "\n";

    int comparisons, index;
    int targets[]={3708,3700};
    cout << "\nLINEAR SEARCH:\n";
    for (int target:targets) {
        index=linearSearch(records,N,target,comparisons);
        cout << "Target " << target << ": "
             << (index>=0?"FOUND":"NOT FOUND")
             << " | Comparisons: " << comparisons << '\n';
    }

    bubbleSort(sorted,N);
    cout << "\nArray after bubble sort: ";
    for (int i=0;i<N;++i) cout << sorted[i].id << ' ';
    cout << "\n\nBINARY SEARCH (sorted array only):\n";
    for (int target:targets) {
        index=binarySearch(sorted,N,target,comparisons);
        cout << "Target " << target << ": "
             << (index>=0?"FOUND":"NOT FOUND")
             << " | Comparisons: " << comparisons << '\n';
    }
    return;
}
} // namespace Part4


int main() {
    cout << "============================================\\n";
    cout << "       DSA ASSIGNMENT 3 - ALL PARTS\\n";
    cout << "       Usman Sharif | F24-0637\\n";
    cout << "============================================\\n\\n";
    Part1::run();
    cout << "\\n\\n";
    Part2::run();
    cout << "\\n\\n";
    Part3::run();
    cout << "\\n\\n";
    Part4::run();
    cout << "\\n\\nAll four assignment parts completed.\\n";
    return 0;
}
