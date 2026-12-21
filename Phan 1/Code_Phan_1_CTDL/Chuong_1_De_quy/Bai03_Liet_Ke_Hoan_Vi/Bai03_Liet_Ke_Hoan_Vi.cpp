// Bai 03 - Liet Ke Hoan Vi
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n;
vector<int> a, ketQua;
vector<bool> daDung;
long long soHoanVi = 0;

void quayLui(int viTri) {
    if (viTri == n) {
        for (int i = 0; i < n; ++i)
            cout << ketQua[i] << (i + 1 == n ? '\n' : ' ');
        ++soHoanVi;
        return;
    }
    for (int i = 0; i < n; ++i) {
        if (!daDung[i]) {
            daDung[i] = true;
            ketQua[viTri] = a[i];
            quayLui(viTri + 1);
            daDung[i] = false;
        }
    }
}

int main() {
    cout << "Nhap n (1..9): ";
    if (!(cin >> n) || n < 1 || n > 9) {
        cout << "Du lieu khong hop le!\n";
        return 0;
    }
    a.resize(n);
    ketQua.resize(n);
    daDung.assign(n, false);
    cout << "Nhap " << n << " so nguyen phan biet: ";
    for (int i = 0; i < n; ++i) {
        if (!(cin >> a[i])) { cout << "Du lieu khong hop le!\n"; return 0; }
    }
    bool trung = false;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (a[i] == a[j]) trung = true;
    if (trung) {
        cout << "Du lieu khong hop le: cac phan tu phai phan biet!\n";
        return 0;
    }
    quayLui(0);
    cout << "Tong so hoan vi: " << soHoanVi << '\n';
    return 0;
}
