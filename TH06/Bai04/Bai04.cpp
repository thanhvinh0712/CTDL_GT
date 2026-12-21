// TH6 - Bai 4: Chuyen trung to ve hau to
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
int pr(string s) {
    return s=="^"?3:s=="*"||s=="/"?2:1;
}
vector<string> tokenize(string s) {
    vector<string>v;
    for(size_t i=0;i<s.size();) {
        if(isspace((unsigned char)s[i])) {
            ++i;
            continue;
        }
        if(isalnum((unsigned char)s[i])||s[i]=='.'||s[i]=='_') {
            size_t j=i+1;
            while(j<s.size()&&(isalnum((unsigned char)s[j])||s[j]=='.'||s[j]=='_'))++j;
            v.push_back(s.substr(i,j-i));
            i=j;
        } else v.push_back(s.substr(i++,1));
    }
    return v;
}
string hauTo(string s) {
    stack<string>st;
    string out;
    bool need=true;
    for(auto t:tokenize(s)) {
        if(t=="(") {
            if(!need)throw runtime_error("Bieu thuc sai");
            st.push(t);
        } else if(t==")") {
            if(need)throw runtime_error("Bieu thuc sai");
            while(!st.empty()&&st.top()!="(") {
                out+=st.top()+" ";
                st.pop();
            }
            if(st.empty())throw runtime_error("Thieu ngoac");
            st.pop();
        } else if(op(t)) {
            if(need)throw runtime_error("Thieu toan hang");
            while(!st.empty()&&op(st.top())&&(pr(st.top())>pr(t)||(pr(st.top())==pr(t)&&t!="^"))) {
                out+=st.top()+" ";
                st.pop();
            }
            st.push(t);
            need=true;
        } else {
            if(!need||!(isalnum((unsigned char)t[0])||t[0]=='_'||t[0]=='.'))throw runtime_error("Bieu thuc sai");
            out+=t+" ";
            need=false;
        }
    }
    if(need)throw runtime_error("Thieu toan hang");
    while(!st.empty()) {
        if(st.top()=="(")throw runtime_error("Thieu ngoac");
        out+=st.top()+" ";
        st.pop();
    }
    return out;
}
int main() {
    string s;
    getline(cin,s);
    try {
        cout<<hauTo(s)<<'\n';
    }
    catch(const exception&e) {
        cout<<e.what()<<'\n';
        return 1;
    }
}
