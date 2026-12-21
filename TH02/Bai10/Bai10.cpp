// TH2 - Bai 10: Tong luy thua chan va x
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
double Mu(double x,int n) {
    return n==0?1:x*Mu(x,n-1);
}
double S(double x,int n) {
    return n==0?x:S(x,n-1)+Mu(x,2*n);
}
int main() {
    double x;
    int n;
    if(!(cin>>x>>n)||n<1||n>500)return 1;
    cout<<setprecision(12)<<S(x,n)<<'\n';
}
