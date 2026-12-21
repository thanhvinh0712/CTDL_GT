// Bai 12 - Tinh Bieu Thuc Hau To
#include <iostream>
#include <sstream>
#include <string>
using namespace std;
 
const long long LIMIT = 1000000000LL;
 
// Ngan xep DSLK don luu cac gia tri trung gian
class NumberStack {
    struct Node {
        long long data;
        Node *next;
        Node(long long x, Node *p) : data(x), next(p) {}
    };
    Node *head = nullptr;
    int count = 0;
public:
    ~NumberStack() {
        long long x;
        while (pop(x)) {}
    }
    void push(long long x) {
        head = new Node(x, head);
        ++count;
    }
    bool pop(long long &x) {
        if (!head) return false;
        Node *p = head;
        x = p->data;
        head = p->next;
        delete p;
        --count;
        return true;
    }
    int size() const { return count; }
};
 
// Chi chap nhan so nguyen trong [-10^9, 10^9]
bool parseNumber(const string &s, long long &v) {
    try {
        size_t used = 0;
        v = stoll(s, &used);
        return used == s.size() && v >= -LIMIT && v <= LIMIT;
    } catch (...) {
        return false;
    }
}
 
// Thuc hien phep toan: lay b truoc, sau do lay a
bool evaluate(const string &postfix, long long &ans,
              string &err) {
    NumberStack st;
    istringstream input(postfix);
    string t;
    int tokens = 0;
    while (input >> t) {
        ++tokens;
        bool op = t == "+" || t == "-" || t == "*" || t == "/";
        if (!op) {
            long long x;
            if (!parseNumber(t, x)) {
                err = "toan hang khong hop le/ngoai gioi han";
                return false;
            }
            st.push(x);
        } else {
            long long b, a;
            if (!st.pop(b) || !st.pop(a)) {
                err = "thieu toan hang";
                return false;
            }
            if (t == "/" && b == 0) {
                err = "chia cho 0";
                return false;
            }
            long long value;
            if (t == "+") value = a + b;
            else if (t == "-") value = a - b;
            else if (t == "*") value = a * b;
            else value = a / b; // Chia nguyen, cat phan thap phan
            if (value < -LIMIT || value > LIMIT) {
                err = "ket qua trung gian vuot gioi han";
                return false;
            }
            st.push(value);
        }
    }
    if (tokens == 0) { err = "bieu thuc rong"; return false; }
    if (st.size() != 1) { err = "thua toan hang"; return false; }
    st.pop(ans);
    return true;
}
 
int main() {
    string postfix, err;
    long long result = 0;
    getline(cin, postfix);
    if (evaluate(postfix, result, err))
        cout << "Ket qua: " << result << '\n';
    else
        cout << "LOI: " << err << '\n';
    return 0;
}
