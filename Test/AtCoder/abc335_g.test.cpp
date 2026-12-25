// #define PROBLEM "https://atcoder.jp/contests/abc335/tasks/abc335_g"
#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
/*
 * AtCoder Beginner Contest 335 G - Discrete Logarithm Problems
 * https://atcoder.jp/contests/abc335/submissions/81660278
 */
#include"../../Src/Number/MultiplicativeGroupModPrime.hpp"
#include<algorithm>
#include<iostream>
#include<vector>
using namespace std;
int main(){
#ifdef ATCODER
    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);
    int N;
    long long P;
    cin>>N>>P;
    vector<long long> ds;
    for (long long p=P-1,i=1;i*i<=p;i++)
        if (p%i==0){
            ds.push_back(i);
            if(i*i<p)
                ds.push_back(p/i);
        }
    ranges::sort(ds);
    zawa::MultiplicativeGroupModPrime<unsigned long long> M(P);
    vector<int>cnt(ssize(ds));
    while(N--){
        long long a;
        cin>>a;
        long long ord=M.order(a);
        auto it=ranges::lower_bound(ds,ord);
        assert(it!=ds.end());
        // cerr<<ds[it-ds.begin()]<<endl;
        cnt[it-ds.begin()]++;
    }
    vector<int> zeta=cnt;
    for (auto d:M.factorize())
        for (int i=0;i<ssize(ds);i++){
            long long v=ds[i]*d.factor();
            auto it=ranges::lower_bound(ds,v);
            if(it==ds.end()or *it!=v)
                continue;
            zeta[it-ds.begin()]+=zeta[i];
        }
    long long ans=0;
    for (int i=0;i<ssize(ds);i++)
        ans+=(long long)cnt[i]*zeta[i];
    cout<<ans<<'\n';
#else
    int a,b;
    cin>>a>>b;
    cout<<a+b<<'\n';
#endif
}
