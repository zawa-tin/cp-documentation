---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Src/Template/TypeAlias.hpp
    title: "\u6A19\u6E96\u30C7\u30FC\u30BF\u578B\u306E\u30A8\u30A4\u30EA\u30A2\u30B9"
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Test/LC/frequency_table_of_tree_distance.test.cpp
    title: Test/LC/frequency_table_of_tree_distance.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/opt/hostedtoolcache/Python/3.12.16/x64/lib/python3.12/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/opt/hostedtoolcache/Python/3.12.16/x64/lib/python3.12/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n  File \"/opt/hostedtoolcache/Python/3.12.16/x64/lib/python3.12/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \                ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n \
    \ File \"/opt/hostedtoolcache/Python/3.12.16/x64/lib/python3.12/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 260, in _resolve\n    raise BundleErrorAt(path, -1, \"no such header\"\
    )\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt: atcoder/convolution.hpp:\
    \ line -1: no such header\n"
  code: "#pragma once\n\n#include\"../../Template/TypeAlias.hpp\"\n\n#include<algorithm>\n\
    #include<concepts>\n#include<numeric>\n#include<ranges>\n#include<utility>\n#include<vector>\n\
    \n#include\"atcoder/convolution.hpp\"\n\nnamespace zawa{\n\nnamespace internal{\n\
    \nstd::vector<i64>convolution(const std::vector<i64>& a,const std::vector<i64>&\
    \ b){\n    constexpr int P=998244353;\n    constexpr int Q=469762049;\n    using\
    \ mint=atcoder::static_modint<Q>;\n\n    auto A=atcoder::convolution<P>(a,b);\n\
    \n    const i64 sum=std::accumulate(a.begin(),a.end(),0LL)\n        *std::accumulate(b.begin(),b.end(),0LL);\n\
    \n    if(sum<P||std::accumulate(A.begin(),A.end(),0LL)==sum)\n        return A;\n\
    \n    auto B=atcoder::convolution<Q>(a,b);\n\n    static const mint inv=mint(P).inv();\n\
    \n    for(int i=0;i<ssize(A);i++)\n        A[i]+=1LL*P*(mint(B[i]-A[i])*inv).val();\n\
    \n    return A;\n}\nstd::vector<i64>convolution_sq(const std::vector<i64>& a){\n\
    \    return convolution(a,a);\n}\n\n}//namespace internal\n\ntemplate<std::integral\
    \ T>\nstd::vector<i64> FrequencyTableOfTreeDistance(std::vector<std::vector<T>>\
    \ G){\n    const i32 N=std::ssize(G);\n    std::vector<int> height(N,1);\n   \
    \ auto dfs1=[&](auto dfs,int v,int p)->int{\n        for(auto it=G[v].begin();it!=G[v].end();){\n\
    \            if(*it!=p){\n                height[v]=std::max(height[v],dfs(dfs,*it,v)+1);\n\
    \                it++;\n            }\n            else\n                it=G[v].erase(it);\n\
    \        }\n        for(int i=1;i<std::ssize(G[v]);i++)\n            if(height[G[v][0]]<height[G[v][i]])\n\
    \                std::swap(G[v][0],G[v][i]);\n        return height[v];\n    };\n\
    \    dfs1(dfs1,0,-1);\n    std::vector<i64>ans(N);\n    auto dfs2=[&](auto dfs,int\
    \ v)->std::vector<i64>{\n        std::vector<int>path{v};\n        for(int x=v;G[x].size();){\n\
    \            x=G[x][0];\n            path.push_back(x);\n        }\n        const\
    \ int n=std::ssize(path);\n        std::vector P(n,std::vector<i64>(1,1));\n \
    \       std::vector<i64>kiyo(n<<1),cnt(n),GL(n<<1);//GR=cnt\n        for(auto\
    \ [i,x]:path|std::views::enumerate){\n            for(int j=1;j<std::ssize(G[x]);j++){\n\
    \                auto p=dfs(dfs,G[x][j]);\n                p.insert(p.begin(),0);\n\
    \                auto sp=internal::convolution_sq(p);\n                for(int\
    \ k=1;k<std::ssize(sp);k++)\n                    kiyo[k]-=sp[k];\n           \
    \     P[i].resize(std::max(P[i].size(),p.size()));\n                for(int k=1;k<std::ssize(p);k++)\n\
    \                    P[i][k]+=p[k];\n            }\n            auto SP=internal::convolution_sq(P[i]);\n\
    \            for(int j=0;j<std::min(std::ssize(ans),std::ssize(SP));j++)//D(x)\n\
    \                ans[j]-=SP[j];\n            for(int j=1;j<std::ssize(SP);j++)\n\
    \                kiyo[j]+=SP[j];\n            for(int j=0;j<std::ssize(P[i]);j++)\n\
    \                cnt[i+j]+=P[i][j];\n            for(int j=0;j<std::ssize(P[i]);j++)\n\
    \                GL[n-1+j-i]+=P[i][j];\n        }\n        for(int j=1;j<std::min(std::ssize(ans),std::ssize(kiyo));j++)\n\
    \            ans[j]+=kiyo[j]>>1;\n        {\n            auto G=internal::convolution(GL,cnt);\n\
    \            for(int j=n-1;j<std::ssize(G);j++)\n                if(j-n+1<N)\n\
    \                    ans[j-n+1]+=G[j];\n                else\n               \
    \     break;\n        }\n        auto calc=[&](bool strict){\n            for(int\
    \ i=0;i<std::ssize(P);i++){\n                const int d=std::ssize(P[i])-1;\n\
    \                std::vector<i64>Q(d<<1);\n                for(int j=i+1;j<std::min<int>(std::ssize(P),i+2*d+1);j++)\n\
    \                    if(std::ssize(P[j])+strict<=std::ssize(P[i]))\n         \
    \               for(int k=std::max(0,-d-i+j);k<std::ssize(P[j]);k++)\n       \
    \                     Q[k+i-j+d]+=P[j][k];\n                auto conv=internal::convolution(P[i],Q);\n\
    \                for(int j=d+1;j<std::min(std::ssize(conv),std::ssize(ans));j++)\n\
    \                    ans[j-d]-=conv[j];\n            }\n        };\n        calc(false);\n\
    \        std::ranges::reverse(P);\n        calc(true);\n        return cnt;\n\
    \    };\n    dfs2(dfs2,0);\n    return ans;\n}\n\n}//namespace zawa\n"
  dependsOn:
  - Src/Template/TypeAlias.hpp
  isVerificationFile: false
  path: Src/Graph/Tree/FrequencyTableOfTreeDistance.hpp
  requiredBy: []
  timestamp: '2026-12-29 21:15:39+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Test/LC/frequency_table_of_tree_distance.test.cpp
documentation_of: Src/Graph/Tree/FrequencyTableOfTreeDistance.hpp
layout: document
title: "Frequency Table of Tree Distance (\u6728\u306E\u8DDD\u96E2\u306E\u5EA6\u6570\
  \u5206\u5E03)"
---

## 概要

$N$ 頂点の木について、距離がちょうど $d$ である相異なる頂点の組を、すべての $d$ について数え上げる。頂点の組は順序を区別しない。

## ライブラリの使い方

```cpp
template<std::integral T>
std::vector<i64> FrequencyTableOfTreeDistance(std::vector<std::vector<T>> G)
```

$G$ には頂点番号が $0$ 以上 $N$ 未満の重みなし無向木を隣接リストで与える。各辺は両方向に追加する。$N \geq 1$ が必要。

返り値を `ans` とすると、`ans` の長さは $N$ であり、`ans[d]` は $0 \leq u < v < N$ かつ $\mathrm{dist}(u,v)=d$ を満たす組 $(u,v)$ の個数である。距離はパスに含まれる辺数とする。

特に `ans[0]` は $0$ であり、木の直径より大きい添字の要素もすべて $0$ である。

```cpp
// 頂点 0 を中心とする星
std::vector<std::vector<int>> G{
    {1, 2, 3}, {0}, {0}, {0}
};
auto ans = zawa::FrequencyTableOfTreeDistance(G);
// ans = {0, 3, 3, 0}
```

**時間計算量** は最悪 $O(N\sqrt{N})$、**空間計算量** は $O(N)$。

### 注意

- C++23 の `std::views::enumerate` と AtCoder Library の `atcoder/convolution.hpp` を使用する。
- 高さの計算に再帰 DFS を用いる。パスグラフでは再帰の深さが $O(N)$ になるため、スタックサイズに注意すること。
- 法 $998244353$ での畳み込み結果の長さは $2^{23}$ 以下である必要がある。後述するパスの頂点数を $m$ とすると、長さ $2m$ と $m$ の列を畳み込む。したがって $3N-1 \leq 2^{23}$ ならば、木の形によらずこの制約を満たす。

## アルゴリズム

zhoukangyang 氏の [多项式的一些运用 (1)](https://www.cnblogs.com/zkyJuruo/p/18809573) の「树上路径长度统计」に準じている。元記事では逆向きの寄与を引くための配列を二次元の点数え上げで構築し、全体で $O(N\log N)$ 時間としている。本実装ではこの配列を直接加算して構築するため、最悪計算量は $O(N\sqrt{N})$ となる。

頂点 $0$ を根とし、各頂点から部分木の高さが最大の子への辺を選んで木をパスに分解する (Long Path Decomposition)。

分解で得たパスを根に近い順に $v_0,\ldots,v_{m-1}$ とする。$v_i$ 自身と、パスに含まれない子の部分木をまとめて一つのグループとする。グループ内で $v_i$ からの距離が $k$ である頂点数を $P_i[k]$ とする。

### 同じグループに属する頂点対

$P_i$ を自身と畳み込むと、$v_i$ からの距離の和ごとに順序付き頂点対を数えられる。同じ子の部分木に属する頂点対は、その部分木の $v_i$ からの距離分布を自身と畳み込んで引き、再帰先で数える。残った距離が正の項を $2$ で割ると、$v_i$ を経由する順序なし頂点対の個数が得られる。

### 異なるグループに属する頂点対

$i < j$ のとき、$v_i,v_j$ からそれぞれ距離 $a,b$ にある各グループの頂点間の距離は $a+b+j-i$ である。そこで零で初期化した二列 $L,R$ に対し、以下の加算を行う。

- $L[m-1+a-i]$ に $P_i[a]$ を加算する。
- $R[b+j]$ に $P_j[b]$ を加算する。

この二列を畳み込むと、添字 $m-1+d$ に距離 $d$ の頂点対の寄与が集まる。ただし $i=j$ の寄与と、$i\gt j$ で距離を過小評価した寄与も含まれる。前者は $P_i$ の自己畳み込みで、後者は以下の方法で引く。

$h_i$ を $P_i$ の最大添字とする。位置 $i<j$ の組から逆向きに加算される項の距離は $a+b-(j-i)$ である。これが正になるのは $j-i<h_i+h_j$ の場合に限られる。そこで高さが大きい側を固定し、その高さの $2$ 倍の範囲にある相手の距離分布を位置の差だけずらして足し合わせ、固定した側の分布と畳み込む。パスを両方向から走査し、高さが等しい組は片方の走査でのみ扱う。

### 計算量

$h_i$ は $v_i$ から分岐する子を始点とするパスの頂点数の最大値に等しい。分岐がない場合は $0$ とする。各パスは高々一度しか分岐先にならないため、木全体で $\sum_i h_i \leq N$ となる。よって畳み込みに渡す列の長さの総和は $O(N)$ であり、畳み込みには合計 $O(N\log N)$ 時間かかる。

逆向きの寄与を引く際に、相手の距離分布を足し合わせる処理を考える。

- $h_i \leq \sqrt{N}$ のとき、相手は高々 $2h_i$ 個で、各分布の長さは高々 $h_i+1$ なので、位置 $i$ について $O(h_i\sqrt{N})$ 時間かかる。
- $h_i \gt \sqrt{N}$ となる位置は木全体で $O(\sqrt{N})$ 個であり、位置ごとにすべての分布を走査しても $O(N)$ 時間で済む。

以上より全体の時間計算量は $O(N\sqrt{N})$ となる。

## 重心分解との実測比較

Library Checker の Frequency Table of Tree Distance では、$O(N\log^2 N)$ 時間の[重心分解による提出](https://judge.yosupo.jp/submission/254631)が 1820 ms、[本手法による提出](https://judge.yosupo.jp/submission/428516)が 183 ms であった。特にパスグラフの `line_00` では、それぞれ 1820 ms、165 ms であった。

重心分解の提出では、各重心で全体の距離分布と重心を除いた各連結成分の距離分布をそれぞれ自己畳み込みする。畳み込みの呼び出し回数は両手法とも全体で $O(N)$ 回だが、パスグラフでは重心分解の各再帰段階で合計 $O(N)$ の長さの列を処理し、入力長の総和は $\Theta(N\log N)$ になる。一方、本手法ではパスごとに異なるグループ間の寄与を一度の畳み込みでまとめて求め、補正分も含めた入力長の総和は $O(N)$ に収まる。

また、重心分解の提出で用いた `atcoder::convolution_ll` は空でない入力に対して常に $3$ つの法で畳み込む。本手法の提出では非負の係数の総和から剰余による値の変化を検出し、必要な場合のみ $2$ つ目の法で畳み込む。長い列の畳み込みを繰り返す回数と、使用する法の数の両方を抑えたことが、高速化に寄与したと考えられる。なお、提出時期やコンパイラも異なるため、実測の差には分解方法以外の影響も含まれ得る。

### AI利用について

- `internal::convolution`はChatGPTにより生成されました。
- それ以外の全ての実装はChatGPTのアルゴリズムの解説などを経て、人間によって作成されました。
- ドキュメントはChatGPTによって生成されました。

## 更新履歴

- 2026/12/29 作成(ドキュメントはAI生成)
- 2026/12/29 元記事との相違点と重心分解との実測比較を追記
