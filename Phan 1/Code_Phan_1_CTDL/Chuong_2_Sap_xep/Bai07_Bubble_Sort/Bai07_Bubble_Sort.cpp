// Bai 07 - Bubble Sort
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

    for (int i = 0; i < n - 1; ++i) {
        bool daDoiCho = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                daDoiCho = true;
            }
        }
        if (!daDoiCho) break;
    }
    cout << "Day tang dan: ";
    for (auto x : a) cout << x << ' ';
    cout << '\n';
    return 0;
}
