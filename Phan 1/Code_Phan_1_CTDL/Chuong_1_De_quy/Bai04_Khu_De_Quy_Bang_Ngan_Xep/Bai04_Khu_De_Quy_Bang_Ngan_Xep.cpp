// Bai 04 - Khu De Quy Bang Ngan Xep
#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Nhap n (0..20): ";
    if (!(cin >> n) || n < 0 || n > 20) {
        cout << "Du lieu khong hop le!\n";
        return 0;
    }
    unsigned long long nganXep[20];
    int top = -1;
    for (int i = 1; i <= n; ++i) nganXep[++top] = i;

    unsigned long long ketQua = 1;
    while (top >= 0) {
        unsigned long long x = nganXep[top--];
        ketQua *= x;
    }
    cout << n << "! = " << ketQua << '\n';
    return 0;
}
