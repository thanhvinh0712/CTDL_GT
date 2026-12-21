// TH3 - Bai 1: Selection Sort tung buoc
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
void sortChon(vector<int>&a) {
    for(int i=0;i+1<(int)a.size();++i) {
        int m=i;
        for(int j=i+1;j<(int)a.size();++j)if(a[j]<a[m])m=j;
        swap(a[i],a[m]);
        cout<<"Buoc "<<i+1<<": ";
        in(a);
    }
}
int main() {
    auto a=nhap();
    sortChon(a);
    cout<<"Ket qua: ";
    in(a);
}
