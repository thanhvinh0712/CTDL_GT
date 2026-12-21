// TH1 - Bai 3: Phan loai so tu nhien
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
bool nt(int x) {
    if(x<2)return false;
    for(int i=2;i<=x/i;++i)if(x%i==0)return false;
    return true;
}
int main() {
    auto a=nhap();
    for(int x:a)if(x<0)return 1;
    for(int r: {
        1,0
    }) {
        int dem=0;
        for(int x:a)if(x%2==r) {
            cout<<x<<' ';
            ++dem;
        }
        cout<<"; So luong: "<<dem<<'\n';
    }
    for(bool b: {
        true,false
    }) {
        for(int x:a)if(nt(x)==b)cout<<x<<' ';
        cout<<'\n';
    }
}
