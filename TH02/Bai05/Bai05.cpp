// TH2 - Bai 5: Tong nghich dao tong binh phuong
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
long long Tong(int n) {
    return n==0?0:1LL*n*n+Tong(n-1);
}
double S(int n) {
    return n==0?0:1.0/Tong(n)+S(n-1);
}
int main() {
    int n;
    if(!(cin>>n)||n<1||n>1000)return 1;
    cout<<setprecision(12)<<S(n)<<'\n';
}
