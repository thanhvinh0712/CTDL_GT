// TH5 - Bai 4: Quan ly sinh vien bang DSLK don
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
    int ma;
    string ten,lop;
    double toan,ly,hoa;
};
SV nhap() {
    SV s;
    cin>>s.ma;
    getline(cin>>ws,s.ten);
    getline(cin>>ws,s.lop);
    cin>>s.toan>>s.ly>>s.hoa;
    return s;
}
void in(const SV&s) {
    cout<<s.ma<<" | "<<s.ten<<" | "<<s.lop<<" | "<<s.toan<<' '<<s.ly<<' '<<s.hoa<<'\n';
}
void hien(List<SV>&l,function<bool(const SV&)>f) {
    int dem=0;
    for(auto*p=l.first;p;p=p->next)if(f(p->data)) {
        in(p->data);
        ++dem;
    }
    if(!dem)cout<<"Khong tim thay\n";
}
void demToan(List<SV>&l) {
    int n=0;
    for(auto*p=l.first;p;p=p->next)n+=p->data.toan>=5;
    cout<<n<<'\n';
}
void timMa(List<SV>&l,int m) {
    hien(l,[&](const SV&s) {
        return s.ma==m;
    });
}
void xoaMa(List<SV>&l,int m) {
    cout<<"Da xoa: "<<l.eraseIf([&](const SV&s) {
        return s.ma==m;
    },true)<<'\n';
}
void timLop(List<SV>&l,string x) {
    hien(l,[&](const SV&s) {
        return s.lop==x;
    });
}
void timTen(List<SV>&l,string x) {
    hien(l,[&](const SV&s) {
        return s.ten.find(x)!=string::npos;
    });
}
int main() {
    List<SV>l;
    int c,m;
    string x;
    while(cout<<"1 In | 2 Tim ma | 3 Xoa ma | 4 Tim lop | 5 Dem Toan>=5 | 6 Tim ten | 7 Them SV | 0 Thoat\n",cin>>c&&c) {
        switch(c) {
            case 1:hien(l,[](const SV&) {
                return true;
            });
            break;
            case 2:cin>>m;
            timMa(l,m);
            break;
            case 3:cin>>m;
            xoaMa(l,m);
            break;
            case 4:getline(cin>>ws,x);
            timLop(l,x);
            break;
            case 5:demToan(l);
            break;
            case 6:getline(cin>>ws,x);
            timTen(l,x);
            break;
            case 7:l.addLast(nhap());
            break;
        }
    }
}
