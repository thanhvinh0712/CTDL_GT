// TH7 - Bai 4: Quan ly sinh vien bang BST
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
struct SV {
    string ma,ten;
    int lop=0;
    double toan=0,ly=0,hoa=0;
};
struct Node {
    SV s;
    Node*l=nullptr,*r=nullptr;
    Node(SV x):s(x) {
    }
};
bool insert(Node*&p,SV x) {
    if(!p) {
        p=new Node(x);
        return true;
    }
    if(x.ma==p->s.ma)return false;
    return insert(x.ma<p->s.ma?p->l:p->r,x);
}
Node*find(Node*p,string ma) {
    while(p&&p->s.ma!=ma)p=ma<p->s.ma?p->l:p->r;
    return p;
}
void in(const SV&s) {
    cout<<s.ma<<" | "<<s.lop<<" | "<<s.ten<<" | "<<s.toan<<' '<<s.ly<<' '<<s.hoa<<" | TB="<<(s.toan+s.ly+s.hoa)/3<<'\n';
}
void inorder(Node*p,bool giam=false) {
    if(!p)return;
    inorder(giam?p->r:p->l,giam);
    in(p->s);
    inorder(giam?p->l:p->r,giam);
}
void collect(Node*p,vector<SV>&v) {
    if(!p)return;
    v.push_back(p->s);
    collect(p->l,v);
    collect(p->r,v);
}
void clear(Node*&p) {
    if(p) {
        clear(p->l);
        clear(p->r);
        delete p;
        p=nullptr;
    }
}
void add(Node*&p,bool coLop) {
    SV s;
    cin>>s.ma;
    if(coLop)cin>>s.lop;
    getline(cin>>ws,s.ten);
    if(!(cin>>s.toan>>s.ly>>s.hoa))return;
    if(coLop&&(s.ma.size()>9||s.ten.size()>254)) {
        cout<<"Ma/ten qua dai\n";
        return;
    }
    if(!insert(p,s))cout<<"Trung ma\n";
}
void save(Node*p) {
    ofstream f("sinhvien.txt");
    if(!f) {
        cout<<"Loi ghi file\n";
        return;
    }
    vector<SV>v;
    collect(p,v);
    f<<v.size()<<'\n';
    for(auto&s:v)f<<quoted(s.ma)<<' '<<s.lop<<' '<<quoted(s.ten)<<' '<<s.toan<<' '<<s.ly<<' '<<s.hoa<<'\n';
    cout<<"Da luu file\n";
}
void load(Node*&p,bool coLop) {
    ifstream f("sinhvien.txt");
    int n;
    if(!(f>>n)||n<0) {
        cout<<"Loi doc file\n";
        return;
    }
    Node*tmp=nullptr;
    for(int i=0;i<n;++i) {
        SV s;
        if(!(f>>quoted(s.ma)>>s.lop>>quoted(s.ten)>>s.toan>>s.ly>>s.hoa)||(coLop&&(s.ma.size()>9||s.ten.size()>254))||!insert(tmp,s)) {
            clear(tmp);
            cout<<"File sai dinh dang hoac trung ma\n";
            return;
        }
    }
    clear(p);
    p=tmp;
    cout<<"Da doc file\n";
}
void byName(Node*p) {
    vector<SV>v;
    collect(p,v);
    sort(v.begin(),v.end(),[](const SV&a,const SV&b) {
        return a.ten==b.ten?a.ma<b.ma:a.ten<b.ten;
    });
    for(auto&s:v)in(s);
}
void searchSV(Node*p,bool edit) {
    string ma;
    cin>>ma;
    Node*q=find(p,ma);
    if(!q) {
        cout<<"Khong tim thay\n";
        return;
    }
    if(!edit) {
        in(q->s);
        return;
    }
    int c;
    while(cout<<"1 In thong tin | 2 Cap nhat ten, Toan, Ly | 0 Quay lai\n",cin>>c&&c) {
        if(c==1)in(q->s);
        else if(c==2) {
            getline(cin>>ws,q->s.ten);
            cin>>q->s.toan>>q->s.ly;
        }
    }
}
int main() {
    Node*p=nullptr;
    int c;
    while(cout<<"1 Them | 2 In theo ma | 3 Tim/sua | 4 Luu | 5 Doc | 6 In theo ten | 0 Thoat\n",cin>>c&&c) {
        switch(c) {
            case 1:add(p,false);
            break;
            case 2:inorder(p);
            break;
            case 3:searchSV(p,true);
            break;
            case 4:save(p);
            break;
            case 5:load(p,false);
            break;
            case 6:byName(p);
            break;
        }
    }
    clear(p);
}
