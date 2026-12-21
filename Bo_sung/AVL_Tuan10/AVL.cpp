// Bo sung: Cay AVL (muc tieu tuan 10, khong tinh vao 47 bai)
#include <iostream>
#include <algorithm>
using namespace std;
struct Node {
    int key, h=1;
    Node *left=nullptr,*right=nullptr;
    Node(int x):key(x) {
    }
};
int height(Node*p) {
    return p?p->h:0;
}
void update(Node*p) {
    p->h=1+max(height(p->left),height(p->right));
}
int balance(Node*p) {
    return height(p->left)-height(p->right);
}
Node* rightRotate(Node*y) {
    Node*x=y->left;
    y->left=x->right;
    x->right=y;
    update(y);
    update(x);
    return x;
}
Node* leftRotate(Node*x) {
    Node*y=x->right;
    x->right=y->left;
    y->left=x;
    update(x);
    update(y);
    return y;
}
Node* rebalance(Node*p) {
    if(!p)return p;
    update(p);
    int b=balance(p);
    if(b>1) {
        if(balance(p->left)<0)p->left=leftRotate(p->left);
        return rightRotate(p);
    }
    if(b< -1) {
        if(balance(p->right)>0)p->right=rightRotate(p->right);
        return leftRotate(p);
    }
    return p;
}
Node* insert(Node*p,int x) {
    if(!p)return new Node(x);
    if(x<p->key)p->left=insert(p->left,x);
    else if(x>p->key)p->right=insert(p->right,x);
    else return p;
    return rebalance(p);
}
Node* erase(Node*p,int x) {
    if(!p)return nullptr;
    if(x<p->key)p->left=erase(p->left,x);
    else if(x>p->key)p->right=erase(p->right,x);
    else {
        if(!p->left||!p->right) {
            Node*q=p->left?p->left:p->right;
            delete p;
            return q;
        }
        Node*q=p->right;
        while(q->left)q=q->left;
        p->key=q->key;
        p->right=erase(p->right,q->key);
    }
    return rebalance(p);
}
bool find(Node*p,int x) {
    while(p) {
        if(x==p->key)return true;
        p=x<p->key?p->left:p->right;
    }
    return false;
}
void inorder(Node*p) {
    if(!p)return;
    inorder(p->left);
    cout<<p->key<<' ';
    inorder(p->right);
}
void preorder(Node*p) {
    if(!p)return;
    cout<<p->key<<' ';
    preorder(p->left);
    preorder(p->right);
}
void clear(Node*p) {
    if(p) {
        clear(p->left);
        clear(p->right);
        delete p;
    }
}
int main() {
    Node*p=nullptr;
    int c,x;
    while(cout<<"1 Them | 2 Xoa | 3 Tim | 4 Inorder | 5 Preorder | 6 Chieu cao | 0 Thoat\n",cin>>c&&c) {
        if(c==1) {
            if(!(cin>>x))break;
            p=insert(p,x);
        } else if(c==2) {
            if(!(cin>>x))break;
            p=erase(p,x);
        } else if(c==3) {
            if(!(cin>>x))break;
            cout<<(find(p,x)?"Tim thay":"Khong tim thay")<<'\n';
        } else if(c==4) {
            inorder(p);
            cout<<'\n';
        } else if(c==5) {
            preorder(p);
            cout<<'\n';
        } else if(c==6)cout<<height(p)<<'\n';
    }
    clear(p);
}
