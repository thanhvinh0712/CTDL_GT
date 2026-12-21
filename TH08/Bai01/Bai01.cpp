// TH8 - Bai 1: Ma tran ke, bac, lien thong va thanh phan lien thong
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
using Matrix=vector<vector<long long>>;
bool readM(istream&in,Matrix&a) {
    int n;
    if(!(in>>n)||n<1||n>500)return false;
    a.assign(n,vector<long long>(n));
    for(auto&r:a)for(auto&x:r)if(!(in>>x))return false;
    return true;
}
void printM(const Matrix&a,ostream&out=cout) {
    for(auto&r:a) {
        for(auto x:r)out<<x<<' ';
        out<<'\n';
    }
}
bool valid(const Matrix&a,bool weighted) {
    for(int i=0;i<(int)a.size();++i) {
        if(a[i][i]!=0)return false;
        for(auto x:a[i])if(!weighted&&x!=0&&x!=1)return false;
    }
    return true;
}
bool undirected(const Matrix&a) {
    for(int i=0;i<(int)a.size();++i)for(int j=i+1;j<(int)a.size();++j)if(a[i][j]!=a[j][i])return false;
    return true;
}
void dfs(const Matrix&a,int u,vector<bool>&seen,vector<int>&order,bool weak=false) {
    seen[u]=true;
    order.push_back(u);
    for(int v=0;v<(int)a.size();++v)if(!seen[v]&&(a[u][v]!=0||(weak&&a[v][u]!=0)))dfs(a,v,seen,order,weak);
}
vector<int> bfs(const Matrix&a,int u) {
    vector<bool>seen(a.size());
    queue<int>q;
    q.push(u);
    seen[u]=true;
    vector<int>r;
    while(!q.empty()) {
        int x=q.front();
        q.pop();
        r.push_back(x);
        for(int v=0;v<(int)a.size();++v)if(a[x][v]&&!seen[v]) {
            seen[v]=true;
            q.push(v);
        }
    }
    return r;
}
void show(const vector<int>&r) {
    for(int x:r)cout<<x+1<<' ';
    cout<<'\n';
}
int main() {
    Matrix a;
    int c;
    cout<<"1 Nhap ban phim | 2 Doc matranke.txt\n";
    if(!(cin>>c))return 1;
    if(c==1) {
        if(!readM(cin,a))return 1;
    } else if(c==2) {
        ifstream f("matranke.txt");
        if(!readM(f,a))return 1;
    } else return 1;
    if(!valid(a,false)) {
        cout<<"Ma tran khong hop le\n";
        return 1;
    }
    bool und=undirected(a);
    cout<<(und?"Vo huong":"Co huong")<<'\n';
    if(c==1) {
        ofstream f("matranke.txt");
        f<<a.size()<<'\n';
        printM(a,f);
    } else printM(a);
    int n=a.size();
    for(int i=0;i<n;++i) {
        int in=0,out=0;
        for(int j=0;j<n;++j) {
            out+=a[i][j]!=0;
            in+=a[j][i]!=0;
        }
        cout<<"Dinh "<<i+1<<": ";
        if(und)cout<<out;
        else cout<<"Bac vao="<<in<<" Bac ra="<<out;
        cout<<'\n';
    }
    vector<bool>seen(n);
    int k=0;
    for(int u=0;u<n;++u)if(!seen[u]) {
        vector<int>r;
        dfs(a,u,seen,r,!und);
        cout<<"TPLT "<<++k<<": ";
        show(r);
    }
    cout<<(k==1?"Lien thong":"Khong lien thong")<<(und?"":" (yeu)")<<'\n';
    if(!und) {
        Matrix at=a;
        for(int i=0;i<n;++i)for(int j=0;j<n;++j)at[i][j]=a[j][i];
        vector<bool>s(n),t(n);
        vector<int>r,w;
        dfs(a,0,s,r);
        dfs(at,0,t,w);
        cout<<(r.size()==a.size()&&w.size()==a.size()?"Lien thong manh":"Khong lien thong manh")<<'\n';
        // Liet ke TPLT manh: giao tap toi duoc va tap co the toi u
        vector<bool>done(n);
        int j=0;
        for(int u=0;u<n;++u)if(!done[u]) {
            vector<bool>f(n),b(n);
            vector<int>x,y,z;
            dfs(a,u,f,x);
            dfs(at,u,b,y);
            for(int v=0;v<n;++v)if(f[v]&&b[v]) {
                z.push_back(v);
                done[v]=true;
            }
            cout<<"TPLT manh "<<++j<<": ";
            show(z);
        }
    }
}
