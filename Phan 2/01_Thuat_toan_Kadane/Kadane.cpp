#include <iostream>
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

// PHAN CHINH: Thuat toan Kadane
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

// Ham ho tro demo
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

int main() {
    int n;
    cout << "Nhap so luong phan tu: ";
    if (!(cin >> n) || n <= 0) {
        cout << "So luong khong hop le!\n";
        return 0;
    }
    Node *head = nullptr, *tail = nullptr;
    cout << "Nhap " << n << " so nguyen: ";
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(cin >> x)) {
            cout << "Du lieu khong hop le!\n";
            clearList(head);
            return 0;
        }
        append(head, tail, x);
    }
    long long maxSum;
    int bestStart, bestEnd;
    if (findMaxSubarray(head, maxSum, bestStart, bestEnd)) {
        cout << "Tong lon nhat: " << maxSum << '\n';
        cout << "Vi tri bat dau: " << bestStart << '\n';
        cout << "Vi tri ket thuc: " << bestEnd << '\n';
        cout << "Doan lien tiep: ";
        printSegment(head, bestStart, bestEnd);
    }
    clearList(head);
    return 0;
}
