// Bai 11 - Trung To Sang Hau To
#include <iostream>
#include <string>
#include <cctype>
using namespace std;
 
const int MAXLEN = 1000;
 
// Ngan xep tu cai dat, luu cac phep toan va dau ngoac
class CharStack {
    char a[MAXLEN];
    int topIdx = -1;
public:
    bool empty() const { return topIdx == -1; }
    void push(char x) { a[++topIdx] = x; }
    char top() const { return a[topIdx]; }
    char pop() { return a[topIdx--]; }
};
 
// Do uu tien: nhan/chia cao hon cong/tru
int priority(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/') return 2;
    return 0;
}
 
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}
 
void appendToken(string &out, const string &token) {
    if (!out.empty()) out += ' ';
    out += token;
}
 
// Duyet trung to trai sang phai, dua toan tu vao ngan xep
bool convert(const string &infix, string &postfix, string &err) {
    if (infix.size() > MAXLEN) {
        err = "bieu thuc qua dai";
        return false;
    }
    CharStack s;
    bool needOperand = true;
    for (size_t i = 0; i < infix.size();) {
        char c = infix[i];
        if (isspace(static_cast<unsigned char>(c))) {
            ++i;
        } else if (isdigit(static_cast<unsigned char>(c))) {
            if (!needOperand) { err = "cu phap"; return false; }
            size_t start = i;
            while (i < infix.size() &&
                   isdigit(static_cast<unsigned char>(infix[i]))) ++i;
            appendToken(postfix, infix.substr(start, i - start));
            needOperand = false;
        } else if (c == '(') {
            if (!needOperand) { err = "cu phap"; return false; }
            s.push(c);
            ++i;
        } else if (c == ')') {
            // Day cac toan tu ra den khi gap dau mo ngoac
            if (needOperand) { err = "cu phap"; return false; }
            bool found = false;
            while (!s.empty()) {
                char x = s.pop();
                if (x == '(') { found = true; break; }
                appendToken(postfix, string(1, x));
            }
            if (!found) { err = "thua dau ')'"; return false; }
            needOperand = false;
            ++i;
        } else if (isOperator(c)) {
            if (needOperand) { err = "cu phap"; return false; }
            while (!s.empty() && s.top() != '(' &&
                   priority(s.top()) >= priority(c)) {
                appendToken(postfix, string(1, s.pop()));
            }
            s.push(c);
            needOperand = true;
            ++i;
        } else {
            err = "ky tu khong hop le";
            return false;
        }
    }
    if (needOperand) { err = "cu phap"; return false; }
    while (!s.empty()) {
        char x = s.pop();
        if (x == '(') { err = "thieu dau ')'"; return false; }
        appendToken(postfix, string(1, x));
    }
    return true;
}
 
int main() {
    string infix, postfix, err;
    getline(cin, infix);
    if (convert(infix, postfix, err)) cout << postfix << '\n';
    else cout << "LOI: " << err << '\n';
    return 0;
}
