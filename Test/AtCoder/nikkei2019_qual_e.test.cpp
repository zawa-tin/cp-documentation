// #define PROBLEM "https://atcoder.jp/contests/nikkei2019-qual/tasks/nikkei2019_qual_e"
#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
/*
 * 全国統一プログラミング王決定戦予選 E - Weights on Vertices and Edges
 * https://atcoder.jp/contests/nikkei2019-qual/submissions/81503872
 */
#include "../../Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp"
#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>
using namespace std;
int main() {
#ifdef ATCODER
    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);
    int N,M;
    cin >> N >> M;
    vector<int> X(N);
    for (auto& x : X)
        cin >> x;
    vector<tuple<int,int,int>> E(M);
    for (auto& [y,a,b] : E) {
        cin >> a >> b >> y;
        a--; b--;
    }
    ranges::sort(E);
    vector<int> EY(N);
    vector<long long> SUMX(N);
    for (int i = 0 ; i < N ; i++)
        SUMX[i]=X[i];
    zawa::DSUMergeTree T(N);
    for (auto [y,a,b] : E) {
        T.merge(a,b,[&](int nd,int u,int v)->void{
                    while (nd>=ssize(EY)) {
                        EY.push_back(0);
                        SUMX.push_back(0);
                    }
                    EY[nd]=y;
                    if (u==v)
                        SUMX[nd]=SUMX[u];
                    else
                        SUMX[nd]=SUMX[u]+SUMX[v];
                });
    }
    vector<int> dp(T.treeSize());
    T.bottomUp([&](int v)->void{
                if (v<N or SUMX[v]>=EY[v])
                    return;
                if (T.right(v)==-1)
                    dp[v]=dp[T.left(v)]+1; 
                else
                    dp[v]=dp[T.left(v)]+dp[T.right(v)]+1;
            });
    cout << dp[T.treeSize()-1] << '\n';
#else
    int a,b;
    cin >> a >> b;
    cout << a+b << '\n';
#endif
}
