#define PROBLEM "https://judge.yosupo.jp/problem/mul_modp_convolution"
#include "../../Src/Number/MultiplicativeGroupModPrime.hpp"
#include "atcoder/modint"
#include "atcoder/convolution"
#include <iostream>
#include <vector>
using namespace std;
using mint=atcoder::modint998244353;
int main(){
    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);
    int P;
    cin>>P;
    vector<mint> A(P),B(P);
    mint SA=0,SB=0;
    for (auto& a:A){
        int x;
        cin>>x;
        a=mint::raw(x);
        SA+=a;
    }
    for (auto& a:B){
        int x;
        cin>>x;
        a=mint::raw(x);
        SB+=a;
    }
    const int g=zawa::MultiplicativeGroupModPrime<unsigned>(P).primitiveRoot();
    vector<int> IDX(P,-1);
    for (int i=0,j=1;i<P-1;i++){
        assert(IDX[j]==-1);
        IDX[j]=i;
        j=(long long)j*g%P;
    }
    vector<mint> AA(P),BB(P);
    for (int i=1;i<P;i++){
        AA[IDX[i]]=A[i];
        BB[IDX[i]]=B[i];
    }
    auto conv=atcoder::convolution(AA,BB);
    vector<mint> C(P);
    for (int i=0,j=1;i<ssize(conv);i++){
        C[j]+=conv[i];
        j=(long long)j*g%P;
    }
    C[0]+=A[0]*SB+SA*B[0]-A[0]*B[0];
    for(int i=0;i<P;i++)
        cout<<C[i].val()<<(i+1==P?'\n':' ');
}
