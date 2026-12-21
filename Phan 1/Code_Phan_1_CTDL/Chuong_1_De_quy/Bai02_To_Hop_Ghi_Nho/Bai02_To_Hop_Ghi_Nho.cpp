// Bai 02 - To Hop Ghi Nho
#include <iostream>
#include <algorithm>
using namespace std;

long long memo[61][61];

long long toHop(int n, int k) {
    if (k == 0 || k == n) return 1;
    if (memo[n][k] != -1) return memo[n][k];
    return memo[n][k] = toHop(n - 1, k - 1) + toHop(n - 1, k);
}

int main() {
    int n, k;
    cout << "Nhap n va k (0 <= k <= n <= 60): ";
    if (!(cin >> n >> k) || n < 0 || n > 60 || k < 0 || k > n) {
        cout << "Du lieu khong hop le!\n";
        return 0;
    }
    for (int i = 0; i <= 60; ++i)
        for (int j = 0; j <= 60; ++j) memo[i][j] = -1;
    int kGoc = k;
    k = min(k, n - k);
    cout << "C(" << n << "," << kGoc << ") = " << toHop(n, k) << '\n';
    return 0;
}
