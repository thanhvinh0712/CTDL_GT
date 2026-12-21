// TH2 - Bai 7: Tong cac giai thua
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <fstream>
#include <queue>
#include <stack>
#include <iomanip>
#include <sstream>
#include <limits>
#include <functional>
using namespace std;
unsigned long long Giaithua(int n) {
    return n==0?1:n*Giaithua(n-1);
}
unsigned long long S(int n) {
    return n==0?0:Giaithua(n)+S(n-1);
}
int main() {
    int n;
    if(!(cin>>n)||n<1||n>20)return 1;
    cout<<setprecision(12)<<S(n)<<'\n';
}
