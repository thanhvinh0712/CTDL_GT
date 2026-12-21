// TH4 - Bai 7: Tim sinh vien tuyen tinh va nhi phan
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
struct SV {
    string ten;
    int nam;
    string email;
};
vector<SV> nhapSV() {
    int n;
    cin>>n;
    vector<SV>a;
    for(int i=0;i<n;++i) {
        SV s;
        getline(cin>>ws,s.ten);
        cin>>s.nam>>s.email;
        a.push_back(s);
    }
    return a;
}
void inSV(const SV&s) {
    cout<<s.ten<<" | "<<s.nam<<" | "<<s.email<<'\n';
}
string key(const SV&s,int k) {
    return k==1?s.ten:s.email;
}
int main() {
    auto a=nhapSV();
    int k;
    cout<<"1 Ho ten; 2 Nam sinh; 3 Email\n";
    if(!(cin>>k)||k<1||k>3)return 1;
    string x;
    getline(cin>>ws,x);
    auto lessSV=[&](const SV&u,const SV&v) {
        return k==2?u.nam<v.nam:key(u,k==1?1:2)<key(v,k==1?1:2);
    };
    SV q {
    };
    if(k==2) {
        try {
            q.nam=stoi(x);
        }
        catch(...) {
            return 1;
        }
    } else if(k==1)q.ten=x;
    else q.email=x;
    auto eq=[&](const SV&s) {
        return !lessSV(s,q)&&!lessSV(q,s);
    };
    cout<<"Tuyen tinh:\n";
    for(auto&s:a)if(eq(s))inSV(s);
    sort(a.begin(),a.end(),lessSV);
    auto range=equal_range(a.begin(),a.end(),q,lessSV);
    cout<<"Nhi phan:\n";
    for(auto it=range.first;it!=range.second;++it)inSV(*it);
    if(range.first==range.second)cout<<"Khong tim thay\n";
}
