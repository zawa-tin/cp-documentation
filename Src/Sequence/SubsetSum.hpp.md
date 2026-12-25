---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Src/Template/TypeAlias.hpp
    title: "\u6A19\u6E96\u30C7\u30FC\u30BF\u578B\u306E\u30A8\u30A4\u30EA\u30A2\u30B9"
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/abc221_g.test.cpp
    title: Test/AtCoder/abc221_g.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/My/Sequence/SubsetSum.test.cpp
    title: Test/My/Sequence/SubsetSum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Src/Sequence/SubsetSum.hpp\"\n\n#line 2 \"Src/Template/TypeAlias.hpp\"\
    \n\n#include <cstdint>\n#include <cstddef>\n\nnamespace zawa {\n\nusing i16 =\
    \ std::int16_t;\nusing i32 = std::int32_t;\nusing i64 = std::int64_t;\nusing i128\
    \ = __int128_t;\n\nusing u8 = std::uint8_t;\nusing u16 = std::uint16_t;\nusing\
    \ u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\nusing usize = std::size_t;\n\
    \n} // namespace zawa\n#line 4 \"Src/Sequence/SubsetSum.hpp\"\n\n#include <algorithm>\n\
    #include <concepts>\n#include <cassert>\n#include <iterator>\n#include <numeric>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace zawa {\n\
    \ntemplate <std::signed_integral T>\nclass SubsetSum {\npublic:\n\n    SubsetSum()\
    \ : m_pos{0},m_neg{0},m_nonzero{-1},m_a{},m_dp(1),m_ep(1),m_latest{0},m_next{}\
    \ {}\n\n    SubsetSum(const std::vector<T>& a) : SubsetSum() {\n        usize\
    \ pos=0,neg=0;\n        for (T x : a) {\n            if (x>=0)\n             \
    \   pos+=x;\n            else\n                neg+=-x;\n        }\n        m_a.reserve(a.size());\n\
    \        m_dp.reserve(pos+1);\n        m_ep.reserve(neg+1);\n        for (T x\
    \ : a)\n            addInternal(x);\n    }\n\n    void add(T x) {\n        addInternal(x);\n\
    \    }\n\n    i32 operator[](T x) const {\n        if (x >= 0)\n            return\
    \ static_cast<usize>(x)<=m_pos?m_dp[x]:-1;\n        else\n            return static_cast<usize>(-x)<=m_neg?m_ep[-x]:-1;\n\
    \    }\n\n    inline usize aSize() const noexcept {\n        return m_a.size();\n\
    \    }\n\n    inline T a(usize i) const noexcept {\n        assert(i<aSize());\n\
    \        return m_a[i];\n    }\n\n    bool can(T x) const {\n        return (*this)[x]!=-1;\n\
    \    }\n\n    std::optional<std::vector<i32>> recover(T x) const {\n        if\
    \ (!can(x))\n            return std::nullopt;\n        std::vector<i32> res;\n\
    \        while (x!=0) {\n            i32 i=(*this)[x]-1;\n            assert(i>=0);\n\
    \            res.push_back(i);\n            x-=m_a[i];\n        }\n        std::ranges::reverse(res);\n\
    \        return res;\n    }\n\nprivate:\n\n    usize m_pos=0,m_neg=0;\n\n    i32\
    \ m_nonzero=-1;\n\n    std::vector<T> m_a;\n\n    std::vector<i32> m_dp,m_ep;\n\
    \n    std::vector<T> m_latest,m_next;\n\n    i32& dp(T x) {\n        return x>=0?m_dp[x]:m_ep[-x];\n\
    \    }\n\n    void addInternal(T x) {\n        if (x==0) {\n            m_a.push_back(x);\n\
    \            return;\n        }\n        const T l=-static_cast<T>(m_neg)+x;\n\
    \        const T r=static_cast<T>(m_pos)+x;\n        if (x>=0) {\n           \
    \ m_pos+=x;\n            m_dp.resize(m_pos+1,-1);\n        }\n        else {\n\
    \            m_neg+=-x;\n            m_ep.resize(m_neg+1,-1);\n        }\n   \
    \     if (m_nonzero==-1) {\n            (x>=0?m_dp[x]:m_ep[-x])=std::ssize(m_a)+1;\n\
    \            m_latest=std::vector<T>{x};\n            m_nonzero=std::ssize(m_a);\n\
    \            m_a.push_back(x);\n            return;\n        }\n        const\
    \ i32 idx=std::ssize(m_a)+1;\n        const T diff=m_a[m_nonzero];\n        auto\
    \ isNew=[&](T s)->bool{\n            if (s<l or r<s or dp(s)!=-1)\n          \
    \      return false;\n            const i32 v=dp(s-x);\n            return v!=-1\
    \ and v!=idx;\n        };\n        m_next.clear();\n        auto upd=[&](T s)->void{\n\
    \            while (isNew(s)) {\n                m_next.push_back(s);\n      \
    \          dp(s)=idx;\n                s+=diff;\n            }\n        };\n \
    \       const T sum=static_cast<T>(m_pos)-static_cast<T>(m_neg);\n        for\
    \ (T y : m_latest){\n            upd(y+diff);\n            upd(sum-y);\n     \
    \   }\n        m_latest.swap(m_next);\n        m_nonzero=std::ssize(m_a);\n  \
    \      m_a.push_back(x);\n    }\n};\n\n} // namespace zawa\n"
  code: "#pragma once\n\n#include \"../Template/TypeAlias.hpp\"\n\n#include <algorithm>\n\
    #include <concepts>\n#include <cassert>\n#include <iterator>\n#include <numeric>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace zawa {\n\
    \ntemplate <std::signed_integral T>\nclass SubsetSum {\npublic:\n\n    SubsetSum()\
    \ : m_pos{0},m_neg{0},m_nonzero{-1},m_a{},m_dp(1),m_ep(1),m_latest{0},m_next{}\
    \ {}\n\n    SubsetSum(const std::vector<T>& a) : SubsetSum() {\n        usize\
    \ pos=0,neg=0;\n        for (T x : a) {\n            if (x>=0)\n             \
    \   pos+=x;\n            else\n                neg+=-x;\n        }\n        m_a.reserve(a.size());\n\
    \        m_dp.reserve(pos+1);\n        m_ep.reserve(neg+1);\n        for (T x\
    \ : a)\n            addInternal(x);\n    }\n\n    void add(T x) {\n        addInternal(x);\n\
    \    }\n\n    i32 operator[](T x) const {\n        if (x >= 0)\n            return\
    \ static_cast<usize>(x)<=m_pos?m_dp[x]:-1;\n        else\n            return static_cast<usize>(-x)<=m_neg?m_ep[-x]:-1;\n\
    \    }\n\n    inline usize aSize() const noexcept {\n        return m_a.size();\n\
    \    }\n\n    inline T a(usize i) const noexcept {\n        assert(i<aSize());\n\
    \        return m_a[i];\n    }\n\n    bool can(T x) const {\n        return (*this)[x]!=-1;\n\
    \    }\n\n    std::optional<std::vector<i32>> recover(T x) const {\n        if\
    \ (!can(x))\n            return std::nullopt;\n        std::vector<i32> res;\n\
    \        while (x!=0) {\n            i32 i=(*this)[x]-1;\n            assert(i>=0);\n\
    \            res.push_back(i);\n            x-=m_a[i];\n        }\n        std::ranges::reverse(res);\n\
    \        return res;\n    }\n\nprivate:\n\n    usize m_pos=0,m_neg=0;\n\n    i32\
    \ m_nonzero=-1;\n\n    std::vector<T> m_a;\n\n    std::vector<i32> m_dp,m_ep;\n\
    \n    std::vector<T> m_latest,m_next;\n\n    i32& dp(T x) {\n        return x>=0?m_dp[x]:m_ep[-x];\n\
    \    }\n\n    void addInternal(T x) {\n        if (x==0) {\n            m_a.push_back(x);\n\
    \            return;\n        }\n        const T l=-static_cast<T>(m_neg)+x;\n\
    \        const T r=static_cast<T>(m_pos)+x;\n        if (x>=0) {\n           \
    \ m_pos+=x;\n            m_dp.resize(m_pos+1,-1);\n        }\n        else {\n\
    \            m_neg+=-x;\n            m_ep.resize(m_neg+1,-1);\n        }\n   \
    \     if (m_nonzero==-1) {\n            (x>=0?m_dp[x]:m_ep[-x])=std::ssize(m_a)+1;\n\
    \            m_latest=std::vector<T>{x};\n            m_nonzero=std::ssize(m_a);\n\
    \            m_a.push_back(x);\n            return;\n        }\n        const\
    \ i32 idx=std::ssize(m_a)+1;\n        const T diff=m_a[m_nonzero];\n        auto\
    \ isNew=[&](T s)->bool{\n            if (s<l or r<s or dp(s)!=-1)\n          \
    \      return false;\n            const i32 v=dp(s-x);\n            return v!=-1\
    \ and v!=idx;\n        };\n        m_next.clear();\n        auto upd=[&](T s)->void{\n\
    \            while (isNew(s)) {\n                m_next.push_back(s);\n      \
    \          dp(s)=idx;\n                s+=diff;\n            }\n        };\n \
    \       const T sum=static_cast<T>(m_pos)-static_cast<T>(m_neg);\n        for\
    \ (T y : m_latest){\n            upd(y+diff);\n            upd(sum-y);\n     \
    \   }\n        m_latest.swap(m_next);\n        m_nonzero=std::ssize(m_a);\n  \
    \      m_a.push_back(x);\n    }\n};\n\n} // namespace zawa\n"
  dependsOn:
  - Src/Template/TypeAlias.hpp
  isVerificationFile: false
  path: Src/Sequence/SubsetSum.hpp
  requiredBy: []
  timestamp: '2026-12-23 19:24:12+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Test/My/Sequence/SubsetSum.test.cpp
  - Test/AtCoder/abc221_g.test.cpp
documentation_of: Src/Sequence/SubsetSum.hpp
layout: document
title: "\u90E8\u5206\u548C\u554F\u984C (Subset Sum)"
---

## 概要

```cpp
template <std::signed_integral T>
class SubsetSum
```

整数列 $A$ に対して、整数 $x$ を部分列の総和として表現できるかを判定する。表現できる場合は、そのような部分列を一つ復元できる。負数や $0$ を含む列にも対応し、末尾に要素を追加しながら問い合わせることができる。

空の部分列の総和は $0$ とする。以下、$N$ を列の長さ、$S = \sum_{i=0}^{N-1} \lvert A_i\rvert$ とする。

## 使い方

```cpp
zawa::SubsetSum<int> ss(std::vector<int>{4, 0, -7});
ss.can(-3);      // true
ss[-3];          // 3 (先頭 3 要素で初めて表現できる)
ss.recover(-3);  // 添字列 {0, 2}
ss.recover(0);   // 空の添字列
ss.recover(2);   // std::nullopt

ss.add(5);
ss[2];           // 4
ss.recover(2);   // 添字列 {0, 2, 3}
```

### 構築・要素の追加

```cpp
SubsetSum()
SubsetSum(const std::vector<T>& a)
void add(T x)
```

デフォルトコンストラクタは空列から、引数に数列を渡した場合はその数列から構築する。`add(x)` は列の末尾に $x$ を追加する。

構築とその後の `add` にかかる時間計算量は、最終的な $N, S$ に対して合計 $O(N+S+1)$。空間計算量も $O(N+S+1)$。

### 数列へのアクセス

```cpp
usize aSize() const noexcept
T a(usize i) const noexcept
```

`aSize()` は現在の列の長さを、`a(i)` は $A_i$ を返す。添字は $0$ 始まりで、$0 \le i < N$ を満たす必要がある。いずれも時間計算量は $O(1)$。

### 判定

```cpp
bool can(T x) const
i32 operator[](T x) const
```

`can(x)` は総和が $x$ となる部分列が存在するかを返す。`operator[]` は、先頭 $r$ 要素からそのような部分列を選べる最小の $r$ を返す。表現できない場合は $-1$ を返す。特に `ss[0]` は常に $0$ である。

先頭 $r$ 要素に限って判定するには、`int p = ss[x];` として `0 \le p && p \le r` を調べればよい。いずれも時間計算量は $O(1)$。

### 復元

```cpp
std::optional<std::vector<i32>> recover(T x) const
```

総和が $x$ となる部分列の添字を $0$ 始まりの昇順で返す。表現できない場合は `std::nullopt` を返す。$x=0$ の場合は空の `vector` を返す。

復元される部分列は先頭 `ss[x]` 要素に収まる。要素数が最小とは限らない。復元する要素数を $K$ として時間計算量は $O(K+1)$。表現できない場合は $O(1)$。

## 制約

- $N$ は `i32` で表現できること。
- 中間計算でオーバーフローしないこと。例えば $2S$ が `T` で表現できれば、更新時に等差数列の次の項を計算する際にもオーバーフローしない。
- 負の値 $x$ を問い合わせる際は、`-x` がオーバーフローしないこと。

## アルゴリズム

先頭 $i$ 要素で表現できる総和の集合を $U_i$、$i$ 番目の要素を追加して初めて表現できるようになった総和の集合を $D_i = U_i \setminus U_{i-1}$ とする。$U_0 = \lbrace 0 \rbrace$ である。

各総和 $s$ について、$s \in U_i$ となる最小の $i$ を `dp[s]` に記録する。$i>0$ なら、先頭 $i$ 要素で $s$ を作るには必ず $A_{i-1}$ を選ぶ。従って $s$ から $A_{i-1}$ を引くと `dp` の値が狭義単調に減少する。これを繰り返せば、負数を含む場合でも選んだ添字を降順に復元できる。

### 新しく表現できる総和の列挙

$0$ の追加では $U_i$ は変化しない。実装では元の添字を保持したまま更新を省略する。以下では説明のため $0$ を除いた列を考える。

$D_1 = \lbrace A_0 \rbrace$ である。$i \ge 2$ のとき、今回追加する値を $x=A_{i-1}$、直前の値を $d=A_{i-2}$、追加前の列の総和を $M$ とする。

$$
s \in D_i \iff s \notin U_{i-1} \land s-x \in U_{i-1}
$$

この条件は `dp` を用いて $O(1)$ で判定できる。今回の更新で記録した値は遷移元に使わない。

$D_i$ を公差 $d$ の極大な等差数列に分割する。始点 $s$ は $s \in D_i$ かつ $s-d \notin D_i$ を満たす。次の二通りに場合分けすると、直前の $D_{i-1}$ から始点の候補を列挙できる。

1. $s-d \in U_{i-1}$ の場合、$s-d \in U_{i-2}$ ならば $d$ を加えて $s \in U_{i-1}$ となり矛盾する。従って $y=s-d \in D_{i-1}$ であり、$s=y+d$ となる。
2. $s-d \notin U_{i-1}$ の場合、$s-d \notin D_i$ より $s-d \notin U_i$ なので、$s-x-d \notin U_{i-1}$ である。一方、$s-x \in U_{i-1}$ である。先頭 $i-1$ 要素の中で選んだ添字の補集合を考えると、$y=M-(s-x) \in U_{i-1}$ かつ $y+d \notin U_{i-1}$ となる。従って $y \notin U_{i-2}$ であり、$y \in D_{i-1}$、$s=M+x-y$ を得る。

よって各 $y \in D_{i-1}$ について $y+d$ と $M+x-y$ の二つから探索を開始する。未記録の $D_i$ の要素である間、`dp` に記録して $d$ を加える。公差が負の場合も同様に列挙できる。

### 計算量

候補の個数は $2\lvert D_{i-1}\rvert$ で、各要素は一度だけ記録するため、列挙にかかる時間は $O(\lvert D_{i-1}\rvert+\lvert D_i\rvert)$ である。

負の要素の総和を $L$、正の要素の総和を $R$ とすると、表現できる総和はすべて $[L,R]$ に含まれる。各 $D_i$ は互いに素で、$0$ はどの $D_i$ にも含まれないので、

$$
\sum_i \vert D_i\rvert = \lvert U_N\rvert -1 \le R-L = S
$$

となる。従って、$0$ の処理や配列の拡張も含めて構築にかかる時間は合計 $O(N+S+1)$ である。

## 参考

- [Um_nik, Integer Subset Sum in O(S)](https://codeforces.com/blog/entry/160077)

# 更新履歴

- 2026/12/23: 新規追加 (ドキュメントはAI生成)
