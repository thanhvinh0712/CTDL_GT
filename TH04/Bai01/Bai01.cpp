// TH4 - Bai 1: Tim kiem tuan tu tung buoc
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
    for(int i=0;i<(int)a.size();++i) {
        cout<<"So sanh vi tri "<<i+1<<": "<<a[i]<<'\n';
        if(a[i]==x)return i;
    }
    return -1;
}
int main() {
    auto a=nhap();
    int x;
    cin>>x;
    int k=tim(a,x);
    cout<<(k<0?"Khong tim thay":"Tim thay vi tri "+to_string(k+1))<<'\n';
}
