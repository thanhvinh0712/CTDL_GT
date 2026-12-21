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

// PHAN CHINH: Giai phong va in danh sach
void clearList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

void printList(Node* head) {
    for (Node* p = head; p != nullptr; p = p->next)
        cout << p->data << ' ';
    cout << '\n';
}
int main() {
    int n, x;
    Node *head = nullptr, *tail = nullptr;
    cout << "Nhap so luong: ";
    if (!(cin >> n) || n < 0) return 1;
    cout << "Nhap cac so: ";
    for (int i = 0; i < n; ++i) {
        if (!(cin >> x)) { clearList(head); tail = nullptr; return 1; }
        append(head, tail, x);
    }
    cout << "Danh sach: "; printList(head);
    clearList(head); tail = nullptr;
    cout << "Da giai phong danh sach.\n";
}
