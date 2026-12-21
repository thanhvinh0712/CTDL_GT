// TH1 - Bai 4: Thong ke mang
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
    if(a.empty())return 1;
    long long tong=0,tnt=0,tcp=0;
    int cnt=0,le=0,am=0,duong=0,first=-1;
    for(size_t i=0;i<a.size();++i) {
        int x=a[i];
        tong+=x;
        le+=x%2!=0;
        if(nt(x)) {
            tnt+=x;
            ++cnt;
            if(first<0)first=i;
        }
        if(x<0&&(am==0||x>am))am=x;
        if(x>0&&(duong==0||x<duong))duong=x;
        if(x>=0) {
            long long r=sqrt(x);
            if(r*r==x)tcp+=x;
        }
    }
    cout<<"Max: "<<*max_element(a.begin(),a.end())<<"\nMin: "<<*min_element(a.begin(),a.end())<<"\nTong: "<<tong<<"\nTBC: "<<double(tong)/a.size()<<"\nTong NT: "<<tnt<<"\nDem NT: "<<cnt<<"\nAm lon nhat: ";
    if(am)cout<<am;
    else cout<<"Khong co";
    cout<<"\nDuong nho nhat: ";
    if(duong)cout<<duong;
    else cout<<"Khong co";
    cout<<"\nTong chinh phuong: "<<tcp<<"\nLe: "<<le<<"\nChan: "<<a.size()-le<<"\nDoi xung: "<<(equal(a.begin(),a.end(),a.rbegin())?"Co":"Khong")<<"\nNT dau tien: ";
    if(first>=0)cout<<a[first]<<" (vi tri "<<first+1<<')';
    else cout<<"Khong co";
    cout<<'\n';
}
