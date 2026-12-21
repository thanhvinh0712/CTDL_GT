// Bai 06 - Insertion Sort
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cout << "Nhap n (1..100000): ";
    if (!(cin >> n) || n < 1 || n > 100000) {
        cout << "Du lieu khong hop le!\n";
        return 0;
    }
    vector<long long> a(n);
    cout << "Nhap day so: ";
    for (auto &x : a) {
        if (!(cin >> x)) { cout << "Du lieu khong hop le!\n"; return 0; }
    }

    for (int i = 1; i < n; ++i) {
        long long khoa = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > khoa) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = khoa;
    }
    cout << "Day tang dan: ";
    for (auto x : a) cout << x << ' ';
    cout << '\n';
    return 0;
}
