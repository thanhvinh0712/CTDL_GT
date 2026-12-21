// Bai 10 - Ngan Xep Mang DSLK
#include <iostream>
#include <string>
using namespace std;
const int MAXN = 100;
 
// Cai dat ngan xep bang mang co kich thuoc toi da 100
class MangStack {
    int a[MAXN];
    int topIdx = -1;
public:
    bool push(int x) {
        if (topIdx == MAXN - 1) return false;
        a[++topIdx] = x;
        return true;
    }
    bool pop(int &x) {
        if (topIdx == -1) return false;
        x = a[topIdx--];
        return true;
    }
    bool peek(int &x) const {
        if (topIdx == -1) return false;
        x = a[topIdx];
        return true;
    }
    bool empty() const { return topIdx == -1; }
    int size() const { return topIdx + 1; }
};
 
// Cai dat ngan xep bang danh sach lien ket don
class DSLKStack {
    struct Node {
        int data;
        Node *next;
        Node(int x, Node *p) : data(x), next(p) {}
    };
    Node *head = nullptr;
    int count = 0;
public:
    // Giai phong bo nho tranh ro ri
    ~DSLKStack() {
        int x;
        while (pop(x)) {}
    }
    // Chen nut moi o dau danh sach (dinh ngan xep)
    bool push(int x) {
        head = new Node(x, head);
        ++count;
        return true;
    }
    bool pop(int &x) {
        if (!head) return false;
        Node *p = head;
        x = p->data;
        head = head->next;
        delete p;
        --count;
        return true;
    }
    bool peek(int &x) const {
        if (!head) return false;
        x = head->data;
        return true;
    }
    bool empty() const { return head == nullptr; }
    int size() const { return count; }
};
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
 
    int q;
    if (!(cin >> q) || q < 0) {
        cout << "LOI: so thao tac\n";
        return 0;
    }
    MangStack a;
    DSLKStack b;
    for (int i = 0; i < q; ++i) {
        string cmd;
        if (!(cin >> cmd)) {
            cout << "LOI: thieu lenh\n";
            return 0;
        }
        if (cmd == "P") {
            int x;
            if (!(cin >> x)) {
                cout << "LOI: thieu gia tri\n";
                return 0;
            }
            bool okA = a.push(x), okB = b.push(x);
            cout << "PUSH " << x << ": mang="
                 << (okA ? "OK" : "FULL")
                 << ", dslk=" << (okB ? "OK" : "FAIL") << '\n';
        } else if (cmd == "O" || cmd == "T") {
            int x = 0, y = 0;
            bool okA = (cmd == "O") ? a.pop(x) : a.peek(x);
            bool okB = (cmd == "O") ? b.pop(y) : b.peek(y);
            cout << (cmd == "O" ? "POP" : "TOP") << ": mang=";
            if (okA) cout << x; else cout << "EMPTY";
            cout << ", dslk=";
            if (okB) cout << y; else cout << "EMPTY";
            cout << '\n';
        } else if (cmd == "E") {
            cout << "EMPTY: mang=" << a.empty()
                 << ", dslk=" << b.empty() << '\n';
        } else if (cmd == "S") {
            cout << "SIZE: mang=" << a.size()
                 << ", dslk=" << b.size() << '\n';
        } else {
            cout << "LOI: lenh khong hop le\n";
            return 0;
        }
    }
    return 0;
}
