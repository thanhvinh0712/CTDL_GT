// TH8 - Bai 3: DFS va BFS tu file matranke.txt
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
    ifstream f("matranke.txt");
    if(!readM(f,a)||!valid(a,false))return 1;
    int u;
    cout<<"Nhap dinh xuat phat: ";
    if(!(cin>>u)||u<1||u>(int)a.size())return 1;
    vector<bool>s(a.size());
    vector<int>r;
    dfs(a,u-1,s,r);
    cout<<"DFS: ";
    show(r);
    cout<<"BFS: ";
    show(bfs(a,u-1));
}
