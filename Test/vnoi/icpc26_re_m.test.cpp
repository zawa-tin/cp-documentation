// #define PROBLEM "https://oj.vnoi.info/problem/icpc26_re_m"
#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
/*
 * The 2026 ICPC Asia Danang Regional Contest
 * https://oj.vnoi.info/submission/14197218
 */
#include "../../Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp"
#include "../../Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp"
#include "../../Src/Graph/Tree/HeavyLightDecomposition.hpp"
using namespace zawa;
#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>
#include <ranges>
#include <numeric>
using namespace std;
vector<int> MAXMIN(int N,vector<int> X,vector<pair<int,int>> E) {
    vector<vector<int>> G(N);
    for (auto [u,v] : E) {
        G[u].push_back(v);
        G[v].push_back(u);
    }
    vector<int> inv(N,(int)1e9);
    for (int i = 0 ; i < ssize(X) ; i++)
        inv[X[i]]=i;
    vector<int> dep(N),sz(N);
    auto dfs=[&](auto dfs,int v,int p,int d)->int{
        sz[v]=inv[v]<ssize(X);
        dep[v]=d;
        for (int x : G[v])
            if (x!=p) 
                sz[v]+=dfs(dfs,x,v,d+1);
        return sz[v];
    };
    dfs(dfs,0,-1,0);
    vector<int> res(ssize(X),-1);
    for (auto [u,v] : E|views::reverse) {
        if (dep[u]>dep[v])
            swap(u,v);
        if (sz[v]==0 or sz[v]==ssize(X))
            continue;
        vector<int> sub;
        auto dfs2=[&](auto dfs2,int v,int p)->void{
            if (inv[v]<N)
                sub.push_back(inv[v]);
            for (int x : G[v])
                if (x!=p)
                    dfs2(dfs2,x,v);
        };
        dfs2(dfs2,v,u);
        assert(ssize(sub));
        ranges::sort(sub);
        int out=0;
        for (int i = 0 ; i < ssize(sub) ; i++) {
            if (out==sub[i])
                out++;
            else
                break;
        }
        for (int i = 0 ; i < ssize(X) ; i++) {
            if (ranges::binary_search(sub,i))
                res[i]=out;
            else
                res[i]=sub[0];
        }
        break;
    }
    return res;
}
vector<int> MINMAX(int N,vector<int> X,vector<pair<int,int>> E) {
    DSUMergeTree T(N);
    vector<int> inv(N,-1);
    for (int i = 0 ; i < ssize(X) ; i++)
        inv[X[i]]=i;
    vector<int> LEFT(N,-1),RIGHT(N,-1),MAXIDX=inv;
    for (auto [u,v] : E) {
        T.merge(u,v,[&](int nd,int x,int y){
                    while (nd>=ssize(LEFT)) {
                        LEFT.push_back(-1);
                        RIGHT.push_back(-1);
                        MAXIDX.push_back(-1);
                    }    
                    LEFT[nd]=MAXIDX[x];
                    RIGHT[nd]=MAXIDX[y];
                    MAXIDX[nd]=max(LEFT[nd],RIGHT[nd]);
                });
    }
    auto G=T.graph<int>();
    HeavyLightDecomposition HLD(G,(int)T.treeSize()-1);
    vector<int> ord(ssize(X));
    iota(ord.begin(),ord.end(),0);
    ranges::sort(ord,[&](int i,int j)->bool{
                return HLD[X[i]]<HLD[X[j]]; 
            });
    vector<pair<int,int>> res(ssize(X),{-1,(int)1e9});
    auto chopt=[&](pair<int,int>& p,pair<int,int> q) {
        if (p.first<q.first)
            p=q;
        else if (p.first==q.first and p.second<q.second)
            p=q;
    };
    for (int i = 0 ; i < ssize(X) ; i++) {
        if (i+1<ssize(X)) {
            int la=HLD.lca(X[ord[i]],X[ord[i+1]]);
            int idx=LEFT[la]^RIGHT[la]^ord[i];
            int d=HLD.depth(la);
            chopt(res[ord[i]],pair{d,idx});
        }
        if (i) {
            int la=HLD.lca(X[ord[i]],X[ord[i-1]]);
            int idx=LEFT[la]^RIGHT[la]^ord[i];
            int d=HLD.depth(la);
            chopt(res[ord[i]],pair{d,idx});
        }
    }
    vector<int> out(ssize(X));
    for (int i = 0 ; i < ssize(X) ; i++)
        out[i]=res[i].second;
    return out;
}
void solve(int N,vector<int> X,vector<pair<int,int>> E) {
    auto print=[&](const vector<int>& a)->void {
        for (int i = 0 ; i < ssize(a) ; i++)
            cout << a[i]+1 << (i+1==ssize(a)?'\n':' ');
    };
    print(MAXMIN(N,X,E));
    print(MINMAX(N,X,E));
}
int main() {
#ifdef ATCODER
    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);
    int T;
    cin >> T;
    while (T--) {
        int N,M,P;
        cin >> N >> M >> P;
        vector<int> X(P);
        for (int& x : X) {
            cin >> x;
            x--;
        }
        vector<tuple<int,int,int>> E(M);
        for (auto& [w,u,v] : E) {
            cin >> u >> v >> w;
            u--; v--;
        }
        ranges::sort(E);
        DisjointSetUnion dsu(N);
        vector<pair<int,int>> MST;
        MST.reserve(N-1);
        for (auto [_,u,v] : E) 
            if (dsu.merge(u,v))
                MST.push_back({u,v});
        solve(N,X,MST);
    }
#else
    int a,b;
    cin >> a >> b;
    cout << a+b << '\n';
#endif
}
