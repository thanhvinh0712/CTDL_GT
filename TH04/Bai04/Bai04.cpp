// TH4 - Bai 4: Bai toan ga cho bang tim kiem nhi phan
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
int main() {
    int l=0,r=36;
    while(l<=r) {
        int g=(l+r)/2,chan=2*g+4*(36-g);
        cout<<"Ga="<<g<<", chan="<<chan<<'\n';
        if(chan==100) {
            cout<<"Ga: "<<g<<"\nCho: "<<36-g<<'\n';
            break;
        }
        if(chan>100)l=g+1;
        else r=g-1;
    }
}
