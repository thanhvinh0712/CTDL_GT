// Bai 01 - Thap Ha Noi
#include <iostream>
using namespace std;

void thapHaNoi(int n, char nguon, char trungGian, char dich, long long &buoc) {
    if (n == 1) {
        cout << "Buoc " << ++buoc << ": " << nguon << " -> " << dich << '\n';
        return;
    }
    thapHaNoi(n - 1, nguon, dich, trungGian, buoc);
    cout << "Buoc " << ++buoc << ": " << nguon << " -> " << dich << '\n';
    thapHaNoi(n - 1, trungGian, nguon, dich, buoc);
}

int main() {
    int n;
    cout << "Nhap so dia (1..15): ";
    if (!(cin >> n) || n < 1 || n > 15) {
        cout << "Du lieu khong hop le!\n";
        return 0;
    }
    long long buoc = 0;
    thapHaNoi(n, 'A', 'B', 'C', buoc);
    cout << "Tong so buoc: " << buoc << '\n';
    return 0;
}
