// TH7 - Bai 5: BST menu file va hai cach xoa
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
    int key;
    Node*l=nullptr,*r=nullptr;
    Node(int x):key(x) {
    }
};
bool insert(Node*&p,int x) {
    if(!p) {
        p=new Node(x);
        return true;
    }
    if(x==p->key)return false;
    return insert(x<p->key?p->l:p->r,x);
}
Node*find(Node*p,int x) {
    while(p&&p->key!=x)p=x<p->key?p->l:p->r;
    return p;
}
Node*minNode(Node*p) {
    if(p)while(p->l)p=p->l;
    return p;
}
Node*maxNode(Node*p) {
    if(p)while(p->r)p=p->r;
    return p;
}
void erase(Node*&p,int x,bool successor=true) {
    if(!p)return;
    if(x<p->key)erase(p->l,x,successor);
    else if(x>p->key)erase(p->r,x,successor);
    else {
        if(p->l&&p->r) {
            Node*q=successor?minNode(p->r):maxNode(p->l);
            p->key=q->key;
            if(successor)erase(p->r,q->key,successor);
            else erase(p->l,q->key,successor);
        } else {
            Node*q=p;
            p=p->l?p->l:p->r;
            delete q;
        }
    }
}
void traverse(Node*p,int k,ostream&out=cout) {
    if(!p)return;
    if(k==0)out<<p->key<<' ';
    traverse(p->l,k,out);
    if(k==1)out<<p->key<<' ';
    traverse(p->r,k,out);
    if(k==2)out<<p->key<<' ';
}
void show(Node*p,int k) {
    traverse(p,k);
    cout<<'\n';
}
int count(Node*p) {
    return p?1+count(p->l)+count(p->r):0;
}
long long sum(Node*p) {
    return p?p->key+sum(p->l)+sum(p->r):0;
}
int height(Node*p) {
    return p?1+max(height(p->l),height(p->r)):0;
}
void clear(Node*&p) {
    if(p) {
        clear(p->l);
        clear(p->r);
        delete p;
        p=nullptr;
    }
}
void input(Node*&p,istream&in) {
    int n,x;
    if(!(in>>n)||n<0)return;
    for(int i=0;i<n&&in>>x;++i)insert(p,x);
}
void searchKey(Node*p,int x) {
    cout<<(find(p,x)?"Tim thay":"Khong tim thay")<<'\n';
}
void save(Node*p) {
    ofstream f("cay.txt");
    if(!f)return;
    f<<count(p)<<'\n';
    traverse(p,0,f);
    f<<'\n';
}
void load(Node*&p) {
    ifstream f("cay.txt");
    int n,x;
    if(!(f>>n)||n<0)return;
    Node*q=nullptr;
    for(int i=0;i<n;++i) {
        if(!(f>>x)) {
            clear(q);
            return;
        }
        insert(q,x);
    }
    clear(p);
    p=q;
}
int main() {
    Node*p=nullptr;
    int c,x;
    while(cout<<"1 Them | 2 Luu | 3 Doc | 4 Xuat | 5 Inorder | 6 Preorder | 7 Tim | 8 Xoa (ke tiep) | 9 Xoa (tien nhiem) | 0 Thoat\n",cin>>c&&c) {
        switch(c) {
            case 1:cin>>x;
            insert(p,x);
            break;
            case 2:save(p);
            break;
            case 3:load(p);
            break;
            case 4:show(p,2);
            break;
            case 5:show(p,1);
            break;
            case 6:show(p,0);
            break;
            case 7:cin>>x;
            searchKey(p,x);
            break;
            case 8:case 9:cin>>x;
            erase(p,x,c==8);
            break;
        }
    }
    clear(p);
}
