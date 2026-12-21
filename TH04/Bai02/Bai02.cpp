// TH4 - Bai 2: Tim kiem nhi phan tung buoc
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
int tim(const vector<int>&a,int x) {
    int l=0,r=(int)a.size()-1;
    while(l<=r) {
        int m=l+(r-l)/2;
        cout<<"L="<<l+1<<" R="<<r+1<<" Mid="<<m+1<<" gia tri="<<a[m]<<'\n';
        if(a[m]==x)return m;
        if(a[m]<x)l=m+1;
        else r=m-1;
    }
    return -1;
}
int main() {
    auto a=nhap();
    if(!is_sorted(a.begin(),a.end())) {
        cout<<"Can mang tang dan\n";
        return 1;
    }
    int x;
    cin>>x;
    int k=tim(a,x);
    cout<<(k<0?"Khong tim thay":"Tim thay vi tri "+to_string(k+1))<<'\n';
}
