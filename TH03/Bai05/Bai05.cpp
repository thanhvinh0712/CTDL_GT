// TH3 - Bai 5: Heap Sort tung buoc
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
void vun(vector<int>&a,int n,int i) {
    while(true) {
        int m=i,l=2*i+1,r=l+1;
        if(l<n&&a[l]>a[m])m=l;
        if(r<n&&a[r]>a[m])m=r;
        if(m==i)break;
        swap(a[i],a[m]);
        i=m;
    }
}
int main() {
    auto a=nhap();
    int n=a.size();
    for(int i=n/2-1;i>=0;--i) {
        vun(a,n,i);
        cout<<"Vun goc "<<i+1<<": ";
        in(a);
    }
    for(int i=n-1;i>0;--i) {
        swap(a[0],a[i]);
        cout<<"Doi cho: ";
        in(a);
        vun(a,i,0);
        cout<<"Vun lai: ";
        in(a);
    }
    cout<<"Ket qua: ";
    in(a);
}
