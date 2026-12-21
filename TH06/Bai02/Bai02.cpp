// TH6 - Bai 2: Cai dat Queue bang mang vong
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
struct Queue {
    int a[100],front=0,rear=0,dem=0;
    bool isEmpty() {
        return dem==0;
    }
    bool isFull() {
        return dem==100;
    }
    void enqueue(int x) {
        if(isFull())cout<<"Day\n";
        else {
            a[rear]=x;
            rear=(rear+1)%100;
            ++dem;
        }
    }
    void dequeue() {
        if(isEmpty())cout<<"Rong\n";
        else {
            cout<<a[front]<<'\n';
            front=(front+1)%100;
            --dem;
        }
    }
    void peek() {
        if(isEmpty())cout<<"Rong\n";
        else cout<<a[front]<<'\n';
    }
    void print() {
        for(int i=0;i<dem;++i)cout<<a[(front+i)%100]<<' ';
        cout<<'\n';
    }
};
int main() {
    Queue q;
    int c,x;
    while(cout<<"1 Enqueue | 2 Dequeue | 3 Peek | 4 isEmpty | 5 isFull | 6 In | 0 Thoat\n",cin>>c&&c) {
        switch(c) {
            case 1:cin>>x;
            q.enqueue(x);
            break;
            case 2:q.dequeue();
            break;
            case 3:q.peek();
            break;
            case 4:cout<<boolalpha<<q.isEmpty()<<'\n';
            break;
            case 5:cout<<boolalpha<<q.isFull()<<'\n';
            break;
            case 6:q.print();
            break;
        }
    }
}
