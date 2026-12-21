#include <iostream>
#include <vector>
using namespace std;

// Cau truc danh sach lien ket don
struct Node {
    int data;
    Node* next;
    explicit Node(int x) : data(x), next(nullptr) {}
};

void append(Node*& head, Node*& tail, int x) {
    Node* node = new Node(x);
    if (head == nullptr) head = tail = node;
    else { tail->next = node; tail = node; }
}

// Ham ho tro: Kadane va danh sach
bool findMaxSubarray(Node* head, long long& maxSum, int& bestStart, int& bestEnd) {
    if (head == nullptr) return false;

    long long currentSum = head->data;
    maxSum = head->data;
    int currentStart = 1;
    bestStart = bestEnd = 1;
    int index = 1;

    for (Node* p = head->next; p != nullptr; p = p->next) {
        ++index;
        if (currentSum + p->data < p->data) {
            currentSum = p->data;
            currentStart = index;
        } else {
            currentSum += p->data;
        }
        if (currentSum > maxSum) {
            maxSum = currentSum;
            bestStart = currentStart;
            bestEnd = index;
        }
    }
    return true;
}

void printSegment(Node* head, int start, int end) {
    int index = 1;
    for (Node* p = head; p != nullptr && index <= end; p = p->next, ++index)
        if (index >= start) cout << p->data << ' ';
    cout << '\n';
}

void clearList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

// PHAN CHINH: Kiem thu tu dong
struct Test { const char* name; vector<int> values; bool ok; long long sum; int start, end; };
int main() {
    vector<Test> tests = {
        {"Hon hop", {-2,1,-3,4,-1,2,1,-5,4}, true,6,4,7},
        {"Toan am", {-2,-3,-1,-5}, true,-1,3,3},
        {"Toan duong", {1,2,3}, true,6,1,3},
        {"Mot phan tu", {-7}, true,-7,1,1},
        {"Rong", {}, false,0,0,0},
        {"Dong hang", {1,-2,1}, true,1,1,1},
        {"So 0", {0,0}, true,0,1,1},
        {"Tong lon", {2147483647,2147483647}, true,4294967294LL,1,2}
    };
    int passed = 0;
    for (const Test& t : tests) {
        Node *head = nullptr, *tail = nullptr;
        for (int x : t.values) append(head, tail, x);
        long long sum = 0; int start = 0, end = 0;
        bool ok = findMaxSubarray(head, sum, start, end);
        bool pass = ok == t.ok && (!ok || (sum == t.sum && start == t.start && end == t.end));
        cout << t.name << ": " << (pass ? "PASS" : "FAIL") << '\n';
        if (ok) { cout << "Tong: " << sum << ", vi tri: " << start << "-" << end << " | "; printSegment(head,start,end); }
        else cout << "Danh sach rong\n";
        passed += pass;
        clearList(head); tail = nullptr;
    }
    cout << "Ket qua: " << passed << "/" << tests.size() << "\n";
    return passed == (int)tests.size() ? 0 : 1;
}
