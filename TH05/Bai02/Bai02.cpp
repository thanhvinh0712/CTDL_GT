// TH5 - Bai 2: Danh sach lien ket vong doi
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
struct Node {
    int data;
    Node*next,*prev;
    Node(int x):data(x),next(this),prev(this) {
    }
};
struct List {
    Node*first=nullptr;
    void add(int x,bool dau) {
        Node*p=new Node(x);
        if(!first) {
            first=p;
            return;
        }
        Node*last=first->prev;
        p->prev=last;
        p->next=first;
        last->next=p;
        first->prev=p;
        if(dau)first=p;
    }
    void themDau(int x) {
        add(x,true);
    }
    void themCuoi(int x) {
        add(x,false);
    }
    void nhieu(int n,bool dau) {
        int x;
        while(n-->0&&cin>>x)add(x,dau);
    }
    void nth(int n) {
        if(!first||n<1) {
            cout<<"Khong tim thay\n";
            return;
        }
        Node*p=first;
        while(--n) {
            p=p->next;
            if(p==first) {
                cout<<"Khong tim thay\n";
                return;
            }
        }
        cout<<p->data<<'\n';
    }
    void print() {
        if(first) {
            Node*p=first;
            do {
                cout<<p->data<<' ';
                p=p->next;
            }
            while(p!=first);
        }
        cout<<'\n';
    }
    ~List() {
        if(first) {
            Node*p=first->next;
            while(p!=first) {
                Node*q=p;
                p=p->next;
                delete q;
            }
            delete first;
        }
    }
};
int main() {
    List l;
    int c,x;
    while(cout<<"1 Them dau | 2 Them cuoi | 3 Nhieu dau | 4 Nhieu cuoi | 5 Nut thu n | 6 In | 0 Thoat\n",cin>>c&&c) {
        if(c==6) {
            l.print();
            continue;
        }
        if(c<1||c>5)continue;
        if(!(cin>>x))break;
        switch(c) {
            case 1:l.themDau(x);
            break;
            case 2:l.themCuoi(x);
            break;
            case 3:case 4:l.nhieu(x,c==3);
            break;
            case 5:l.nth(x);
            break;
        }
    }
}
