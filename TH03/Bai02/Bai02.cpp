// TH3 - Bai 2: Insertion Sort doc tep va ghi tung buoc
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
void sortChen(vector<int>&a,ostream&out) {
    for(int i=1;i<(int)a.size();++i) {
        int x=a[i],j=i-1;
        while(j>=0&&a[j]>x) {
            a[j+1]=a[j];
            --j;
        }
        a[j+1]=x;
        out<<"Buoc "<<i<<": ";
        in(a,out);
    }
}
int main() {
    ifstream f("input.txt");
    int n;
    if(!(f>>n)||n<0||n>100000)return 1;
    vector<int>a(n);
    for(int&x:a)if(!(f>>x))return 1;
    ofstream out("output.txt");
    if(!out)return 1;
    sortChen(a,out);
    out<<"Ket qua: ";
    in(a,out);
    cout<<"Da ghi output.txt\n";
}
