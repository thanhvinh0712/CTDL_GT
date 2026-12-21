// TH2 - Bai 3: Tong long nhau so le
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
    return n==0?0:2LL*n-1+Tong(n-1);
}
long long S(int n) {
    return n==0?0:Tong(n)+S(n-1);
}
int main() {
    int n;
    if(!(cin>>n)||n<1||n>1000)return 1;
    cout<<setprecision(12)<<S(n)<<'\n';
}
