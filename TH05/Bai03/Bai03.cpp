// TH5 - Bai 3: Danh sach sinh vien theo diem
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
struct SV {
    string ten,ma;
    double diem;
};
SV nhap() {
    SV s;
    getline(cin>>ws,s.ten);
    cin>>s.ma>>s.diem;
    return s;
}
void in(const SV&s) {
    cout<<s.ma<<" | "<<s.ten<<" | "<<s.diem<<'\n';
}
void hien(List<SV>&l) {
    for(auto*p=l.first;p;p=p->next)in(p->data);
}
void xoa(List<SV>&l) {
    cout<<"Da xoa: "<<l.eraseIf([](const SV&s) {
        return s.diem>9;
    })<<'\n';
}
void sap(List<SV>&l) {
    l.sortBy([](const SV&a,const SV&b) {
        return a.diem<b.diem;
    });
}
int main() {
    List<SV>l;
    int c;
    while(cout<<"1 Them dau | 2 Xoa diem >9 | 3 Sap tang diem | 4 In | 0 Thoat\n",cin>>c&&c) {
        if(c==1)l.addFirst(nhap());
        else if(c==2)xoa(l);
        else if(c==3)sap(l);
        else if(c==4)hien(l);
    }
}
