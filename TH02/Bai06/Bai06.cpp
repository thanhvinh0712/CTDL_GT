// TH2 - Bai 6: Tong (2i+1)/(2i+2), i=0..n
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
double S(int n) {
    return n==0?0.5:(2.0*n+1)/(2*n+2)+S(n-1);
}
int main() {
    int n;
    if(!(cin>>n)||n<0||n>1000)return 1;
    cout<<setprecision(12)<<S(n)<<'\n';
}
