// TH5 - Bai 1: Quan ly danh sach lien ket don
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
    Node*next;
    Node(int x):data(x),next(nullptr) {
    }
};
struct List {
    Node*head=nullptr,*tail=nullptr;
    void first(int x) {
        Node*p=new Node(x);
        p->next=head;
        head=p;
        if(!tail)tail=p;
    }
    void last(int x) {
        Node*p=new Node(x);
        if(tail)tail->next=p;
        else head=p;
        tail=p;
    }
    Node*find(int x) {
        for(Node*p=head;p;p=p->next)if(p->data==x)return p;
        return nullptr;
    }
    Node*nth(int n) {
        if(n<1)return nullptr;
        Node*p=head;
        while(p&&--n)p=p->next;
        return p;
    }
    int count() {
        int n=0;
        for(Node*p=head;p;p=p->next)++n;
        return n;
    }
    void after(int x,int y) {
        Node*p=find(x);
        if(!p) {
            cout<<"Khong tim thay\n";
            return;
        }
        Node*q=new Node(y);
        q->next=p->next;
        p->next=q;
        if(tail==p)tail=q;
    }
    void delFirst() {
        if(!head)return;
        Node*p=head;
        head=head->next;
        delete p;
        if(!head)tail=nullptr;
    }
    void delLast() {
        if(!head)return;
        if(head==tail) {
            delFirst();
            return;
        }
        Node*p=head;
        while(p->next!=tail)p=p->next;
        delete tail;
        tail=p;
        p->next=nullptr;
    }
    void clear() {
        while(head)delFirst();
    }
    void print() {
        for(Node*p=head;p;p=p->next)cout<<p->data<<' ';
        cout<<'\n';
    }
    ~List() {
        clear();
    }
};
int main() {
    List l;
    int c,x,y,n;
    while(cout<<"1 Them dau | 2 Them cuoi | 3 Nhieu dau | 4 Nhieu cuoi | 5 Nut thu n | 6 Tim | 7 Them sau | 8 Dem | 9 Xoa dau | 10 Xoa cuoi | 11 Xoa het | 12 In | 0 Thoat\n",cin>>c&&c) {
        switch(c) {
            case 1:cin>>x;
            l.first(x);
            break;
            case 2:cin>>x;
            l.last(x);
            break;
            case 3:case 4:cin>>n;
            while(n-->0&&cin>>x) {
                if(c==3)l.first(x);
                else l.last(x);
            }
            break;
            case 5: {
                cin>>n;
                Node*p=l.nth(n);
                if(p)cout<<p->data<<'\n';
                else cout<<"Khong tim thay\n";
                break;
            }
            case 6:cin>>x;
            cout<<(l.find(x)?"Tim thay":"Khong tim thay")<<'\n';
            break;
            case 7:cin>>x>>y;
            l.after(x,y);
            break;
            case 8:cout<<l.count()<<'\n';
            break;
            case 9:l.delFirst();
            break;
            case 10:l.delLast();
            break;
            case 11:l.clear();
            break;
            case 12:l.print();
            break;
            default:cout<<"Lua chon sai\n";
        }
    }
}
