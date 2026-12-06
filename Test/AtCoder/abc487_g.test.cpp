// #define PROBLEM "https://atcoder.jp/contests/abc487/tasks/abc487_g"
#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
/*
 * AtCoder Beginner Contest 487 G - D///v///s///ble
 * https://atcoder.jp/contests/abc487/submissions/81330770
 */
#include "../../Src/Utility/BinarySearch.hpp"
#include "../../Src/Sequence/InclusionExclusionTransform.hpp"
#include <iostream>
#include <numeric>
using namespace std;
int main() {
#ifdef ATCODER
    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);
    int N;
    cin >> N;
    vector<long long> A(N),B(N);
    const long long INF=(long long)4e18;
    for (int i = 0 ; i < N ; i++) 
        cin >> A[i] >> B[i];
    vector<long long> LCM(1<<N,1),sum(1<<N);
    for (int b = 1 ; b < (1<<N) ; b++) {
        for (int i = 0 ; i < N and LCM[i] <= INF ; i++) 
            if (b>>i&1) {
                long long g=gcd(LCM[b],A[i]);
                LCM[b]/=g;
                if (LCM[b]>INF/A[i])
                    LCM[b]=INF+1;
                else
                    LCM[b]*=A[i];
            }
        for (int i = 0 ; i < N ; i++)
            if (b>>i&1)
                sum[b]+=B[i];
    }
    auto f=[&](long long x)->bool{
        vector<long long> dp(1<<N);
        for (int i = 1 ; i < (1<<N) ; i++)
            dp[i]=x/LCM[i];
        zawa::InclusionExclusionTransform(N,dp);
        for (int i = 1 ; i < (1<<N) ; i++)
            if (sum[i]>dp[i])
                return false;
        return true;
    };
    long long ans=zawa::BinarySearch(INF,0LL,f);
    cout << ans << '\n';
#else
    int a,b;
    cin >> a >> b;
    cout << a+b << '\n';
#endif
}
