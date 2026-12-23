// #define PROBLEM "https://atcoder.jp/contests/abc221/tasks/abc221_g"
#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
/*
 * AtCoder Beginner Contest 221 G- Jumping sequence
 * https://atcoder.jp/contests/abc221/submissions/81632891
 */
#include "../../Src/Sequence/SubsetSum.hpp"
#include <iostream>
using namespace std;
int main() {
#ifdef ATCODER
    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);
    int N,A,B;
    cin>>N>>A>>B; 
    vector<int> D(N);
    int s=0;
    for (auto& x : D) {
        cin>>x;
        s+=x;
        x*=2;
    }
    zawa::SubsetSum<int> solver{D};
    auto get=[&](int val)->vector<bool>{
        auto vec=solver.recover(val);
        if (!vec) {
            cout << "No\n";
            exit(0);
        }
        vector<bool> res(N);
        for (int i : *vec)
            res[i]=1;
        return res;
    };
    auto plus=get(A+B+s),minus=get(A-B+s); 
    cout << "Yes\n";
    for (int i = 0 ; i < N ; i++) {
        if (plus[i] and minus[i])
            cout << 'R';
        else if (plus[i] and !minus[i])
            cout << 'U';
        else if (!plus[i] and minus[i])
            cout << 'D';
        else
            cout << 'L';
    }
    cout << '\n';
#else
    int a,b;
    cin>>a>>b;
    cout<<a+b<<'\n';
#endif
}
