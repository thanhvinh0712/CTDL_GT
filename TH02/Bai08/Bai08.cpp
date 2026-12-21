// TH2 - Bai 8: Tong mang de quy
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
vector<int> nhap() {
    int n;
    if(!(cin>>n)||n<0||n>100000) throw runtime_error("n khong hop le");
    vector<int>a(n);
    for(int &x:a) if(!(cin>>x)) throw runtime_error("Thieu du lieu");
    return a;
}
void in(const vector<int>&a, ostream& out=cout) {
    for(int x:a) out<<x<<' ';
    out<<'\n';
}
long long tong(const vector<int>&a,int n) {
    return n==0?0:a[n-1]+tong(a,n-1);
} int main() {
    auto a=nhap();
    if(a.size()>5000)return 1;
    cout<<tong(a,a.size())<<'\n';
}
