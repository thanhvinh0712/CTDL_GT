// Bai 09 - So Sanh 4 Thuat Toan
#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <iomanip>
using namespace std;
using Clock = chrono::steady_clock;

void selectionSort(vector<int> &a) {
    int n = (int)a.size();
    for (int i = 0; i < n - 1; ++i) {
        int m = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[m]) m = j;
        swap(a[i], a[m]);
    }
}
void insertionSort(vector<int> &a) {
    for (int i = 1; i < (int)a.size(); ++i) {
        int x = a[i], j = i - 1;
        while (j >= 0 && a[j] > x) { a[j + 1] = a[j]; --j; }
        a[j + 1] = x;
    }
}
void bubbleSort(vector<int> &a) {
    for (int i = 0; i + 1 < (int)a.size(); ++i) {
        bool changed = false;
        for (int j = 0; j + 1 < (int)a.size() - i; ++j)
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                changed = true;
            }
        if (!changed) break;
    }
}
int partitionLomuto(vector<int> &a, int l, int r) {
    int pivot = a[r], i = l;
    for (int j = l; j < r; ++j)
        if (a[j] <= pivot) swap(a[i++], a[j]);
    swap(a[i], a[r]);
    return i;
}
void quickSort(vector<int> &a, int l, int r) {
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
template<class F>
double doThoiGian(const vector<int>& goc, F sortFunc, vector<int>& out) {
    double tong = 0;
    for (int lan = 0; lan < 3; ++lan) {
        vector<int> a = goc;
        auto batDau = Clock::now();
        sortFunc(a);
        auto ketThuc = Clock::now();
        if (!is_sorted(a.begin(), a.end())) return -1.0;
        tong += chrono::duration<double, milli>(ketThuc - batDau).count();
        out = a;
    }
    return tong / 3;
}
int main() {
    int n, loai;
    cout << "Nhap n (1..10000) va loai du lieu (1 tang, 2 giam, 3 ngau nhien, 4 trung lap): ";
    if (!(cin >> n >> loai) || n < 1 || n > 10000 || loai < 1 || loai > 4) {
        cout << "Du lieu khong hop le!\n";
        return 0;
    }
    vector<int> goc(n);
    mt19937 rng(12345);
    if (loai == 1) {
        for (int i = 0; i < n; ++i) goc[i] = i;
    } else if (loai == 2) {
        for (int i = 0; i < n; ++i) goc[i] = n - i;
    } else if (loai == 3) {
        uniform_int_distribution<int> dist(-100000, 100000);
        for (int &x : goc) x = dist(rng);
    } else {
        uniform_int_distribution<int> dist(0, 9);
        for (int &x : goc) x = dist(rng);
    }

    vector<int> a1, a2, a3, a4;
    double t1 = doThoiGian(goc, [](vector<int>& a){ selectionSort(a); }, a1);
    double t2 = doThoiGian(goc, [](vector<int>& a){ insertionSort(a); }, a2);
    double t3 = doThoiGian(goc, [](vector<int>& a){ bubbleSort(a); }, a3);
    double t4 = doThoiGian(goc, [](vector<int>& a){ quickSort(a, 0, (int)a.size()-1); }, a4);

    cout << fixed << setprecision(3);
    cout << "Selection Sort: " << t1 << " ms\n";
    cout << "Insertion Sort: " << t2 << " ms\n";
    cout << "Bubble Sort:    " << t3 << " ms\n";
    cout << "Quick Sort:     " << t4 << " ms\n";
    cout << "Kiem tra: " << ((t1 >= 0 && t2 >= 0 && t3 >= 0 && t4 >= 0 && a1 == a2 && a2 == a3 && a3 == a4) ?
         "Ca 4 thuat toan cho day tang dan giong nhau." : "Co loi sap xep!") << '\n';
    return 0;
}
