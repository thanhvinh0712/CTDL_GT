// TH3 - Bai 3: Bubble Sort tung buoc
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
void noiBot(vector<int>&a) {
    for(int i=0;i+1<(int)a.size();++i) {
        bool doi=false;
        for(int j=(int)a.size()-1;j>i;--j)if(a[j]<a[j-1]) {
            swap(a[j],a[j-1]);
            doi=true;
        }
        cout<<"Buoc "<<i+1<<": ";
        in(a);
        if(!doi)break;
    }
}
int main() {
    auto a=nhap();
    noiBot(a);
    cout<<"Ket qua: ";
    in(a);
}
