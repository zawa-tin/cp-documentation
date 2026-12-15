// #define PROBLEM "https://atcoder.jp/contests/abc314/tasks/abc314_f"
#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
/*
 * AtCoder Beginner Contest 314 F - A Certain Game
 * https://atcoder.jp/contests/abc314/submissions/81503711
 */
#include "../../Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp"
#include <cassert>
#include <iostream>
#include <vector>
#include "atcoder/modint"
using mint=atcoder::modint998244353;
using namespace std;
int main() {
#ifdef ATCODER
    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);
    int N;
    cin >> N;
    zawa::DSUMergeTree T(N);
    vector<int> sz(N,1);
    auto merge=[&](int nd,int lch,int rch)->void{
        assert(lch!=rch);
        while (nd>=ssize(sz))
            sz.push_back(0);
        sz[nd]=sz[lch]+sz[rch];
    };
    for (int i = 0 ; i < N - 1 ; i++) {
        int p,q;
        cin >> p >> q;
        p--; q--;
        T.merge(p,q,merge);
    }
    vector<mint> dp(ssize(sz));
    T.topDown([&](int v){
                if (v<N)
                    return;
                int l=T.left(v),r=T.right(v);
                assert(l!=r);
                const mint inv=mint::raw(sz[l]+sz[r]).inv();
                dp[l]=dp[v]+mint::raw(sz[l])*inv;
                dp[r]=dp[v]+mint::raw(sz[r])*inv;
            });
    for (int i = 0 ; i < N ; i++)
        cout << dp[i].val() << (i+1==N?'\n':' ');
#else
    int a,b;
    cin >> a >> b;
    cout << a+b << '\n';
#endif
}
