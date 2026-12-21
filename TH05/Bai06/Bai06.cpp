// TH5 - Bai 6: Quan ly khach hang mua ve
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
struct Khach {
    string cmnd,ten,ga;
    double gia;
};
Khach nhap() {
    Khach k;
    cin>>k.cmnd;
    getline(cin>>ws,k.ten);
    getline(cin>>ws,k.ga);
    cin>>k.gia;
    return k;
}
void in(const Khach&k) {
    cout<<k.cmnd<<" | "<<k.ten<<" | "<<k.ga<<" | "<<k.gia<<'\n';
}
void them(List<Khach>&l,bool dau) {
    Khach k=nhap();
    if(k.cmnd.size()!=10) {
        cout<<"CMND phai co 10 ky tu\n";
        return;
    }
    if(dau)l.addFirst(k);
    else l.addLast(k);
}
void taoLIFO(List<Khach>&l,int n) {
    l.eraseIf([](const Khach&) {
        return true;
    });
    while(n-->0&&cin)them(l,true);
}
void ban(List<Khach>&l,bool lifo) {
    auto*p=l.first;
    if(!p) {
        cout<<"Danh sach rong\n";
        return;
    }  // Danh sach LIFO: cuoi la nguoi dang ky som nhat
    if(lifo)p=l.last;
    string id=p->data.cmnd;
    in(p->data);
    l.eraseIf([&](const Khach&k) {
        return k.cmnd==id;
    },true);
}
void huy(List<Khach>&l,string id) {
    cout<<"Da huy: "<<l.eraseIf([&](const Khach&k) {
        return k.cmnd==id;
    },true)<<'\n';
}
int main() {
    List<Khach>l;
    int c,n;
    bool lifo=false;
    string id;
    while(cout<<"1 Tao danh sach LIFO | 2 Them khach | 3 Ban ve nguoi dang ky truoc | 4 Huy | 5 In | 0 Thoat\n",cin>>c&&c) {
        if(c==1) {
            cin>>n;
            taoLIFO(l,n);
            lifo=true;
        } else if(c==2)them(l,lifo);
        else if(c==3)ban(l,lifo);
        else if(c==4) {
            cin>>id;
            huy(l,id);
        } else if(c==5)for(auto*p=l.first;p;p=p->next)in(p->data);
    }
}
