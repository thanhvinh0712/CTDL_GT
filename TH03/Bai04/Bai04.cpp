// TH3 - Bai 4: Quick Sort tung buoc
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
void quick(vector<int>&a,int l,int r) {
    if(l>=r)return;
    int i=l,j=r,p=a[l+(r-l)/2];
    while(i<=j) {
        while(a[i]<p)++i;
        while(a[j]>p)--j;
        if(i<=j) {
            swap(a[i++],a[j--]);
        }
    }
    cout<<"Phan hoach "<<l+1<<".."<<r+1<<", chot "<<p<<": ";
    in(a);
    if(l<j)quick(a,l,j);
    if(i<r)quick(a,i,r);
}
int main() {
    auto a=nhap();
    quick(a,0,(int)a.size()-1);
    cout<<"Ket qua: ";
    in(a);
}
