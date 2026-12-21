// TH5 - Bai 5: Quan ly sach thu vien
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
template<class T>struct Node {
    T data;
    Node*next=nullptr;
    Node(const T&x):data(x) {
    }
};
template<class T>struct List {
    Node<T>*first=nullptr,*last=nullptr;
    void addFirst(const T&x) {
        auto*p=new Node<T>(x);
        p->next=first;
        first=p;
        if(!last)last=p;
    }
    void addLast(const T&x) {
        auto*p=new Node<T>(x);
        if(last)last->next=p;
        else first=p;
        last=p;
    }
    int eraseIf(function<bool(const T&)> pred,bool once=false) {
        int dem=0;
        Node<T>*p=first,*prev=nullptr;
        while(p) {
            if(pred(p->data)) {
                auto*q=p;
                p=p->next;
                if(prev)prev->next=p;
                else first=p;
                if(last==q)last=prev;
                delete q;
                ++dem;
                if(once)break;
            } else {
                prev=p;
                p=p->next;
            }
        }
        return dem;
    }
    void sortBy(function<bool(const T&,const T&)>cmp) {
        for(auto*p=first;p;p=p->next)for(auto*q=p->next;q;q=q->next)if(cmp(q->data,p->data))swap(p->data,q->data);
    }
    ~List() {
        while(first) {
            auto*p=first;
            first=first->next;
            delete p;
        }
    }
};
struct Sach {
    int id;
    string ma,ten;
    int nam,sl;
};
Sach nhap() {
    Sach s;
    cin>>s.id>>s.ma;
    getline(cin>>ws,s.ten);
    cin>>s.nam>>s.sl;
    return s;
}
void in(const Sach&s) {
    cout<<s.id<<" | "<<s.ma<<" | "<<s.ten<<" | "<<s.nam<<" | "<<s.sl<<'\n';
}
void taoLIFO(List<Sach>&l,int n) {
    l.eraseIf([](const Sach&) {
        return true;
    });
    while(n-->0&&cin)l.addFirst(nhap());
}
void Insert(List<Sach>&l) {
    l.addLast(nhap());
}
void Search(List<Sach>&l,string ten) {
    bool co=false;
    for(auto*p=l.first;p;p=p->next)if(p->data.ten==ten) {
        in(p->data);
        co=true;
    }
    if(!co)cout<<"Khong tim thay\n";
}
void Sort(List<Sach>&l) {
    l.sortBy([](const Sach&a,const Sach&b) {
        return a.sl<b.sl;
    });
}
void hien(List<Sach>&l) {
    for(auto*p=l.first;p;p=p->next)in(p->data);
}
int main() {
    List<Sach>l;
    int c,n;
    string x;
    while(cout<<"1 Tao LIFO | 2 Insert | 3 Search | 4 Sort | 5 In | 0 Thoat\n",cin>>c&&c) {
        switch(c) {
            case 1:cin>>n;
            taoLIFO(l,n);
            break;
            case 2:Insert(l);
            break;
            case 3:getline(cin>>ws,x);
            Search(l,x);
            break;
            case 4:Sort(l);
            break;
            case 5:hien(l);
            break;
        }
    }
}
