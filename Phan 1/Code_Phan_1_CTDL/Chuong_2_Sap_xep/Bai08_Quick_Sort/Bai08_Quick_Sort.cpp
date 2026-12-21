// Bai 08 - Quick Sort
#include <iostream>
#include <vector>
using namespace std;

// Lomuto partition: chon phan tu cuoi doan lam pivot.
int partitionLomuto(vector<long long> &a, int l, int r) {
    long long pivot = a[r];
    int i = l;
    for (int j = l; j < r; ++j) {
        if (a[j] <= pivot) {
            swap(a[i], a[j]);
            ++i;
        }
    }
    swap(a[i], a[r]);
    return i;
}

// Khu de quy nhanh phia lon hon de han che do sau loi goi.
void quickSort(vector<long long> &a, int l, int r) {
    while (l < r) {
        int p = partitionLomuto(a, l, r);
        if (p - l < r - p) {
            quickSort(a, l, p - 1);
            l = p + 1;
        } else {
            quickSort(a, p + 1, r);
            r = p - 1;
        }
    }
}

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
    quickSort(a, 0, n - 1);
    cout << "Day tang dan: ";
    for (auto x : a) cout << x << ' ';
    cout << '\n';
    return 0;
}
