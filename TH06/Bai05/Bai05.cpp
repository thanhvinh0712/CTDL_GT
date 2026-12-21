// TH6 - Bai 5: Chuyen tien to ve hau to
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
    vector<string>v;
    while(f>>t)v.push_back(t);
    if(v.size()==1&&v[0].size()>1&&string("+-*/^").find(v[0][0])!=string::npos) {
        v.clear();
        for(char c:s)if(!isspace((unsigned char)c))v.push_back(string(1,c));
    }
    stack<string>st;
    for(auto it=v.rbegin();it!=v.rend();++it) {
        if(!op(*it))st.push(*it);
        else {
            if(st.size()<2) {
                cout<<"Sai bieu thuc\n";
                return 1;
            }
            string a=st.top();
            st.pop();
            string b=st.top();
            st.pop();
            st.push(a+" "+b+" "+*it);
        }
    }
    if(st.size()!=1) {
        cout<<"Sai bieu thuc\n";
        return 1;
    }
    cout<<st.top()<<'\n';
}
