// TH6 - Bai 6: Tinh gia tri hau to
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
bool op(string s) {
    return s.size()==1&&string("+-*/^").find(s[0])!=string::npos;
}
int main() {
    string s,t;
    getline(cin,s);
    istringstream f(s);
    stack<double>st;
    while(f>>t) {
        if(!op(t)) {
            try {
                size_t pos;
                double x=stod(t,&pos);
                if(pos!=t.size())return 1;
                st.push(x);
            }
            catch(...) {
                return 1;
            }
        } else {
            if(st.size()<2)return 1;
            double b=st.top();
            st.pop();
            double a=st.top();
            st.pop();
            double x=0;
            if(t=="+")x=a+b;
            else if(t=="-")x=a-b;
            else if(t=="*")x=a*b;
            else if(t=="/") {
                if(b==0) {
                    cout<<"Chia cho 0\n";
                    return 1;
                }
                x=a/b;
            } else x=pow(a,b);
            st.push(x);
        }
    }
    if(st.size()!=1)return 1;
    cout<<st.top()<<'\n';
}
