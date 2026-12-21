// TH3 - Bai 6: Sap xep sinh vien theo ho ten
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
int main() {
    auto a=nhapSV();
    for(int i=1;i<(int)a.size();++i) {
        SV x=a[i];
        int j=i-1;
        while(j>=0&&a[j].ten>x.ten) {
            a[j+1]=a[j];
            --j;
        }
        a[j+1]=x;
    }
    for(auto&s:a)inSV(s);
}
