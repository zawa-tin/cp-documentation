#pragma once

#include"../../Template/TypeAlias.hpp"

#include<algorithm>
#include<concepts>
#include<numeric>
#include<ranges>
#include<utility>
#include<vector>

#include"atcoder/convolution.hpp"

namespace zawa{

namespace internal{

std::vector<i64>convolution(const std::vector<i64>& a,const std::vector<i64>& b){
    constexpr int P=998244353;
    constexpr int Q=469762049;
    using mint=atcoder::static_modint<Q>;

    auto A=atcoder::convolution<P>(a,b);

    const i64 sum=std::accumulate(a.begin(),a.end(),0LL)
        *std::accumulate(b.begin(),b.end(),0LL);

    if(sum<P||std::accumulate(A.begin(),A.end(),0LL)==sum)
        return A;

    auto B=atcoder::convolution<Q>(a,b);

    static const mint inv=mint(P).inv();

    for(int i=0;i<ssize(A);i++)
        A[i]+=1LL*P*(mint(B[i]-A[i])*inv).val();

    return A;
}
std::vector<i64>convolution_sq(const std::vector<i64>& a){
    return convolution(a,a);
}

}//namespace internal

template<std::integral T>
std::vector<i64> FrequencyTableOfTreeDistance(std::vector<std::vector<T>> G){
    const i32 N=std::ssize(G);
    std::vector<int> height(N,1);
    auto dfs1=[&](auto dfs,int v,int p)->int{
        for(auto it=G[v].begin();it!=G[v].end();){
            if(*it!=p){
                height[v]=std::max(height[v],dfs(dfs,*it,v)+1);
                it++;
            }
            else
                it=G[v].erase(it);
        }
        for(int i=1;i<std::ssize(G[v]);i++)
            if(height[G[v][0]]<height[G[v][i]])
                std::swap(G[v][0],G[v][i]);
        return height[v];
    };
    dfs1(dfs1,0,-1);
    std::vector<i64>ans(N);
    auto dfs2=[&](auto dfs,int v)->std::vector<i64>{
        std::vector<int>path{v};
        for(int x=v;G[x].size();){
            x=G[x][0];
            path.push_back(x);
        }
        const int n=std::ssize(path);
        std::vector P(n,std::vector<i64>(1,1));
        std::vector<i64>kiyo(n<<1),cnt(n),GL(n<<1);//GR=cnt
        for(auto [i,x]:path|std::views::enumerate){
            for(int j=1;j<std::ssize(G[x]);j++){
                auto p=dfs(dfs,G[x][j]);
                p.insert(p.begin(),0);
                auto sp=internal::convolution_sq(p);
                for(int k=1;k<std::ssize(sp);k++)
                    kiyo[k]-=sp[k];
                P[i].resize(std::max(P[i].size(),p.size()));
                for(int k=1;k<std::ssize(p);k++)
                    P[i][k]+=p[k];
            }
            auto SP=internal::convolution_sq(P[i]);
            for(int j=0;j<std::min(std::ssize(ans),std::ssize(SP));j++)//D(x)
                ans[j]-=SP[j];
            for(int j=1;j<std::ssize(SP);j++)
                kiyo[j]+=SP[j];
            for(int j=0;j<std::ssize(P[i]);j++)
                cnt[i+j]+=P[i][j];
            for(int j=0;j<std::ssize(P[i]);j++)
                GL[n-1+j-i]+=P[i][j];
        }
        for(int j=1;j<std::min(std::ssize(ans),std::ssize(kiyo));j++)
            ans[j]+=kiyo[j]>>1;
        {
            auto G=internal::convolution(GL,cnt);
            for(int j=n-1;j<std::ssize(G);j++)
                if(j-n+1<N)
                    ans[j-n+1]+=G[j];
                else
                    break;
        }
        auto calc=[&](bool strict){
            for(int i=0;i<std::ssize(P);i++){
                const int d=std::ssize(P[i])-1;
                std::vector<i64>Q(d<<1);
                for(int j=i+1;j<std::min<int>(std::ssize(P),i+2*d+1);j++)
                    if(std::ssize(P[j])+strict<=std::ssize(P[i]))
                        for(int k=std::max(0,-d-i+j);k<std::ssize(P[j]);k++)
                            Q[k+i-j+d]+=P[j][k];
                auto conv=internal::convolution(P[i],Q);
                for(int j=d+1;j<std::min(std::ssize(conv),std::ssize(ans));j++)
                    ans[j-d]-=conv[j];
            }
        };
        calc(false);
        std::ranges::reverse(P);
        calc(true);
        return cnt;
    };
    dfs2(dfs2,0);
    return ans;
}

}//namespace zawa
