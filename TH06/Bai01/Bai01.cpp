// TH6 - Bai 1: Cai dat Stack bang mang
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
struct Stack {
    int a[100],top=-1;
    bool isEmpty() {
        return top==-1;
    }
    bool isFull() {
        return top==99;
    }
    void push(int x) {
        if(isFull())cout<<"Day\n";
        else a[++top]=x;
    }
    void pop() {
        if(isEmpty())cout<<"Rong\n";
        else cout<<a[top--]<<'\n';
    }
    void peek() {
        if(isEmpty())cout<<"Rong\n";
        else cout<<a[top]<<'\n';
    }
    void print() {
        for(int i=top;i>=0;--i)cout<<a[i]<<' ';
        cout<<'\n';
    }
};
int main() {
    Stack s;
    int c,x;
    while(cout<<"1 Push | 2 Pop | 3 Peek | 4 isEmpty | 5 isFull | 6 In | 0 Thoat\n",cin>>c&&c) {
        switch(c) {
            case 1:cin>>x;
            s.push(x);
            break;
            case 2:s.pop();
            break;
            case 3:s.peek();
            break;
            case 4:cout<<boolalpha<<s.isEmpty()<<'\n';
            break;
            case 5:cout<<boolalpha<<s.isFull()<<'\n';
            break;
            case 6:s.print();
            break;
        }
    }
}
