// TH4 - Bai 3: Doan ngan nhat co tong >= S bang tim kiem nhi phan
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
int main() {
    auto a=nhap();
    long long s;
    if(!(cin>>s)||s<=0||a.size()<=10||a.size()>=100000||s>=100000000)return 1;
    int n=a.size(),ans=n+1;
    vector<long long>p(n+1);
    for(int i=0;i<n;++i) {
        if(a[i]<=0||a[i]>10000)return 1;
        p[i+1]=p[i]+a[i];
    }
    for(int i=0;i<n;++i) {
        auto it=lower_bound(p.begin()+i+1,p.end(),p[i]+s);
        if(it!=p.end())ans=min(ans,(int)(it-p.begin())-i);
    }
    cout<<(ans==n+1?0:ans)<<'\n';
}
