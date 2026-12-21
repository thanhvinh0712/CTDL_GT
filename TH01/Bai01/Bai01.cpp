// TH1 - Bai 1: Cong hai phan so toi gian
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
int main() {
    long long a,b,c,d;//Khai báo biến
    if(!(cin>>a>>b>>c>>d)||b==0||d==0)return 1;//Nhập và kiểm tra dữ liệu
    // gioi han de tranh tran so
    if(max( {
        abs(a),abs(b),abs(c),abs(d)
    })>1000000000LL)return 1;
    long long tu=a*d+c*b,mau=b*d,g=gcd(tu,mau);//Tính tổng hai phân số
    tu/=g;//Rút gọn phân số
    mau/=g;//Rút gọn phân số
    if(mau<0) {//Xử lý mẫu số âm
        tu=-tu;
        mau=-mau;
    } cout<<tu<<'/'<<mau<<'\n';//in kết quả
}
