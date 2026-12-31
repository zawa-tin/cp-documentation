// #define PROBLEM "https://atcoder.jp/contests/agc030/tasks/agc030_b"
#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
/*
 * AtCoder Grand Contest 030 B - Tree Burning
 * https://atcoder.jp/contests/agc030/submissions/81774526
 */
#include <iostream>
#include <cassert>
#include <vector>
#include <algorithm>
#include"../../Src/DataStructure/Heap/PartitionedProducts.hpp"
namespace zawa {}
using namespace zawa;
using namespace std;
using ll=long long;
using ull=unsigned long long;
/*
 */
struct OP {
    using Element = ll;
    static Element identity() {
        return 0LL;
    }
    static void add(Element& a, int x) {
        a+=x;
    }
    static void remove(Element& a, int x) {
        a-=x;
    }
};
ll solve(int L,vector<int> X){
    const int N=ssize(X);
    ll ans=0;
    ans=max<ll>(ans,X[N-1]);
    ans=max<ll>(ans,L-X[0]);
    {//same
        PartitionedProducts<OP,int> left,right;
        for(int i=1;i<N;i++)
            right.insert(2*(L-X[i]));
        for(int i=0;i+1<N;i++){
            ll val=2LL*X[i]+L-X[i+1];
            right.erase(2*(L-X[i+1]));
            int sz=min(ssize(left),ssize(right));
            left.adjustBig(sz);
            right.adjustBig(sz);
            // cerr<<sz<<"->"<<pair{left.bigSize(),right.bigSize()}<<pair{left.bigProd(),right.bigProd()}<<endl;
            val+=left.bigProd()+right.bigProd();
            // cout<<"even "<<i+1<<" " <<val<<','<<sz<<endl;
            ans=max(ans,val);
            left.insert(2*X[i]);
        }
    }
    {// odd
        PartitionedProducts<OP,int> left,right;
        for(int i=1;i<N;i++)
            right.insert(2*(L-X[i]));
        for(int i=0;i+1<N;i++){
            ll val=X[i]+2LL*(L-X[i+1]);
            right.erase(2*(L-X[i+1]));
            int sz=min(ssize(left)-1,ssize(right));
            if(sz>=0){
                left.adjustBig(sz+1);
                right.adjustBig(sz);
                val+=left.bigProd()+right.bigProd();
            }
            // cout<<"odd "<<i+1<<" " <<val<<endl;
            ans=max(ans,val);
            left.insert(2*X[i]);
        }
    }
    return ans;
}
int main() {
#ifdef ATCODER
    int L,N;
    cin>>L>>N;
    vector<int>X(N);
    for (auto& x : X)
        cin >> x;
    ll ans=solve(L,X);
    for(auto&x:X)
        x=L-x;
    ranges::reverse(X);
    ans=max(ans,solve(L,X));
    cout<<ans<<'\n';
#else
    int a,b;
    cin>>a>>b;
    cout<<a+b<<'\n';
#endif
}
