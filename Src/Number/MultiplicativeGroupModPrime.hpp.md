---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Src/Number/PrimeFactor.hpp
    title: Src/Number/PrimeFactor.hpp
  - icon: ':heavy_check_mark:'
    path: Src/Number/PrimeFactorize.hpp
    title: Src/Number/PrimeFactorize.hpp
  - icon: ':heavy_check_mark:'
    path: Src/Template/TypeAlias.hpp
    title: "\u6A19\u6E96\u30C7\u30FC\u30BF\u578B\u306E\u30A8\u30A4\u30EA\u30A2\u30B9"
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/abc335_g.test.cpp
    title: Test/AtCoder/abc335_g.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/LC/mul_modp_convolution.test.cpp
    title: Test/LC/mul_modp_convolution.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Src/Number/MultiplicativeGroupModPrime.hpp\"\n\n#line 2\
    \ \"Src/Number/PrimeFactorize.hpp\"\n\n#line 2 \"Src/Template/TypeAlias.hpp\"\n\
    \n#include <cstdint>\n#include <cstddef>\n\nnamespace zawa {\n\nusing i16 = std::int16_t;\n\
    using i32 = std::int32_t;\nusing i64 = std::int64_t;\nusing i128 = __int128_t;\n\
    \nusing u8 = std::uint8_t;\nusing u16 = std::uint16_t;\nusing u32 = std::uint32_t;\n\
    using u64 = std::uint64_t;\n\nusing usize = std::size_t;\n\n} // namespace zawa\n\
    #line 2 \"Src/Number/PrimeFactor.hpp\"\n\n#line 4 \"Src/Number/PrimeFactor.hpp\"\
    \n\n#include <type_traits>\n\nnamespace zawa {\n\ntemplate <class T>\nclass PrimeFactor\
    \ {\n    static_assert(std::is_unsigned_v<T>, \"T must be unsigned integer\");\n\
    private:\n    T factor_{};\n    u32 exponent_{};\n\npublic: \n    PrimeFactor()\
    \ = default;\n\n    PrimeFactor(T factor, u32 exponent) : factor_{factor}, exponent_{exponent}\
    \ {}\n\n    inline T factor() const noexcept {\n        return factor_;\n    }\n\
    \n    inline u32 exponent() const noexcept {\n        return exponent_;\n    }\n\
    \n    friend bool operator<(const PrimeFactor<T>& lhs, const PrimeFactor<T>& rhs)\
    \ {\n        return lhs.factor() != rhs.factor() ?\n            lhs.factor() <\
    \ rhs.factor() :\n            lhs.exponent() < rhs.exponent();\n    }\n\n    friend\
    \ bool operator>(const PrimeFactor<T>& lhs, const PrimeFactor<T>& rhs) {\n   \
    \     return lhs.factor() != rhs.factor() ?\n            lhs.factor() > rhs.factor()\
    \ :\n            lhs.exponent() > rhs.exponent();\n    }\n};\n\n} // namespace\
    \ zawa\n#line 5 \"Src/Number/PrimeFactorize.hpp\"\n\n#include <cassert>\n#line\
    \ 8 \"Src/Number/PrimeFactorize.hpp\"\n#include <utility>\n#include <vector>\n\
    \nnamespace zawa {\n\ntemplate <class T>\nstd::vector<PrimeFactor<T>> PrimeFactorize(T\
    \ x) {\n    static_assert(std::is_unsigned_v<T>, \"T must be unsigned integer\"\
    );\n    assert(x > T{0});\n    std::vector<PrimeFactor<T>> res;\n    for (T f{2}\
    \ ; u64{f} * f <= x ; f++) {\n        u32 exp{};\n        while (x % f == 0) {\n\
    \            exp++;\n            x /= f;\n        }\n        if (exp) {\n    \
    \        res.emplace_back(f, exp);\n        }\n    }\n    if (x > T{1}) {\n  \
    \      res.emplace_back(x, u32{1});\n    }\n    return res;\n}\n\n} // namespace\
    \ zawa\n#line 4 \"Src/Number/MultiplicativeGroupModPrime.hpp\"\n\n#line 6 \"Src/Number/MultiplicativeGroupModPrime.hpp\"\
    \n#include <concepts>\n#include <random>\n\nnamespace zawa {\n\ntemplate <std::unsigned_integral\
    \ T>\nclass MultiplicativeGroupModPrime{\npublic:\n\n    explicit MultiplicativeGroupModPrime(T\
    \ P) : m_P{P},m_fact{PrimeFactorize<T>(P-1)},m_g{0} {\n        // TODO: \u9AD8\
    \u901F\u7D20\u6570\u5224\u5B9A\u3092\u30E9\u30A4\u30D6\u30E9\u30EA\u5316\u3057\
    \u305F\u3089\u3001P\u306E\u7D20\u6570\u304B\u3069\u3046\u304B\u3092\u30C1\u30A7\
    \u30C3\u30AF\u3059\u308B\n        assert(P>=2);\n    }\n\n    inline T P() const\
    \ noexcept{\n        return m_P;\n    }\n\n    T pow(T a,T exp) const {\n    \
    \    a%=P();\n        T res=1%P();\n        for ( ; exp ; exp>>=1){\n        \
    \    if(exp&1)\n                res=__uint128_t{res}*a%P();\n            a=__uint128_t{a}*a%P();\n\
    \        }\n        return res;\n    }\n\n    T primitiveRoot(){\n        return\
    \ m_g?m_g:findRoot();\n    }\n\n    T order(T x){\n        x%=P();\n        assert(x%P());\n\
    \        if (P()==2)\n            return 1;\n        const usize n=m_fact.size();\n\
    \        if (m_prods.empty()){\n            m_prods.resize(n<<1,1);\n        \
    \    for (usize i=0;i<n;i++)\n                for (usize j=0;j<m_fact[i].exponent();j++)\n\
    \                    m_prods[n+i]*=m_fact[i].factor();\n            for (usize\
    \ i=n;--i;)\n                m_prods[i]=m_prods[i<<1|0]*m_prods[i<<1|1];\n   \
    \     }\n        std::vector<T> pw(n<<1);\n        pw[1]=x;\n        for (usize\
    \ i=1;i<n;i++){\n            pw[i<<1|0]=pow(pw[i],m_prods[i<<1|1]);\n        \
    \    pw[i<<1|1]=pow(pw[i],m_prods[i<<1|0]);\n        }\n        T res=1;\n   \
    \     for (usize i=0;i<n;i++)\n            while (pw[n+i]!=T{1}){\n          \
    \      res*=m_fact[i].factor();\n                pw[n+i]=pow(pw[n+i],m_fact[i].factor());\n\
    \            }\n        return res;\n    }\n\n    inline std::vector<PrimeFactor<T>>\
    \ factorize() const noexcept{\n        return m_fact;\n    }\n\nprivate:\n\n \
    \   T findRoot(){\n        if (m_P==2)\n            return m_g=1;\n        else\
    \ if (m_P==998244353)\n            return m_g=3;\n        else if (m_P==1000000007)\n\
    \            return m_g=5;\n        else{\n            std::mt19937 mt{42};\n\
    \            std::uniform_int_distribution<T> dist(1,P()-1);\n            while\
    \ (true){\n                T g=dist(mt);\n                bool ok=1;\n       \
    \         for (auto d:m_fact){\n                    if (pow(g,(P()-1)/d.factor())==1)\n\
    \                        ok=0;\n                    if (!ok)\n               \
    \         break;\n                }\n                if (ok)\n               \
    \     return m_g=g;\n            }\n        }\n    }\n\n    T m_P;\n\n    std::vector<PrimeFactor<T>>\
    \ m_fact;\n\n    std::vector<T> m_prods;\n\n    T m_g=0;\n\n};\n\n} // namespace\
    \ zawa\n"
  code: "#pragma once\n\n#include \"./PrimeFactorize.hpp\"\n\n#include <cassert>\n\
    #include <concepts>\n#include <random>\n\nnamespace zawa {\n\ntemplate <std::unsigned_integral\
    \ T>\nclass MultiplicativeGroupModPrime{\npublic:\n\n    explicit MultiplicativeGroupModPrime(T\
    \ P) : m_P{P},m_fact{PrimeFactorize<T>(P-1)},m_g{0} {\n        // TODO: \u9AD8\
    \u901F\u7D20\u6570\u5224\u5B9A\u3092\u30E9\u30A4\u30D6\u30E9\u30EA\u5316\u3057\
    \u305F\u3089\u3001P\u306E\u7D20\u6570\u304B\u3069\u3046\u304B\u3092\u30C1\u30A7\
    \u30C3\u30AF\u3059\u308B\n        assert(P>=2);\n    }\n\n    inline T P() const\
    \ noexcept{\n        return m_P;\n    }\n\n    T pow(T a,T exp) const {\n    \
    \    a%=P();\n        T res=1%P();\n        for ( ; exp ; exp>>=1){\n        \
    \    if(exp&1)\n                res=__uint128_t{res}*a%P();\n            a=__uint128_t{a}*a%P();\n\
    \        }\n        return res;\n    }\n\n    T primitiveRoot(){\n        return\
    \ m_g?m_g:findRoot();\n    }\n\n    T order(T x){\n        x%=P();\n        assert(x%P());\n\
    \        if (P()==2)\n            return 1;\n        const usize n=m_fact.size();\n\
    \        if (m_prods.empty()){\n            m_prods.resize(n<<1,1);\n        \
    \    for (usize i=0;i<n;i++)\n                for (usize j=0;j<m_fact[i].exponent();j++)\n\
    \                    m_prods[n+i]*=m_fact[i].factor();\n            for (usize\
    \ i=n;--i;)\n                m_prods[i]=m_prods[i<<1|0]*m_prods[i<<1|1];\n   \
    \     }\n        std::vector<T> pw(n<<1);\n        pw[1]=x;\n        for (usize\
    \ i=1;i<n;i++){\n            pw[i<<1|0]=pow(pw[i],m_prods[i<<1|1]);\n        \
    \    pw[i<<1|1]=pow(pw[i],m_prods[i<<1|0]);\n        }\n        T res=1;\n   \
    \     for (usize i=0;i<n;i++)\n            while (pw[n+i]!=T{1}){\n          \
    \      res*=m_fact[i].factor();\n                pw[n+i]=pow(pw[n+i],m_fact[i].factor());\n\
    \            }\n        return res;\n    }\n\n    inline std::vector<PrimeFactor<T>>\
    \ factorize() const noexcept{\n        return m_fact;\n    }\n\nprivate:\n\n \
    \   T findRoot(){\n        if (m_P==2)\n            return m_g=1;\n        else\
    \ if (m_P==998244353)\n            return m_g=3;\n        else if (m_P==1000000007)\n\
    \            return m_g=5;\n        else{\n            std::mt19937 mt{42};\n\
    \            std::uniform_int_distribution<T> dist(1,P()-1);\n            while\
    \ (true){\n                T g=dist(mt);\n                bool ok=1;\n       \
    \         for (auto d:m_fact){\n                    if (pow(g,(P()-1)/d.factor())==1)\n\
    \                        ok=0;\n                    if (!ok)\n               \
    \         break;\n                }\n                if (ok)\n               \
    \     return m_g=g;\n            }\n        }\n    }\n\n    T m_P;\n\n    std::vector<PrimeFactor<T>>\
    \ m_fact;\n\n    std::vector<T> m_prods;\n\n    T m_g=0;\n\n};\n\n} // namespace\
    \ zawa\n"
  dependsOn:
  - Src/Number/PrimeFactorize.hpp
  - Src/Template/TypeAlias.hpp
  - Src/Number/PrimeFactor.hpp
  isVerificationFile: false
  path: Src/Number/MultiplicativeGroupModPrime.hpp
  requiredBy: []
  timestamp: '2026-12-26 01:36:34+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Test/AtCoder/abc335_g.test.cpp
  - Test/LC/mul_modp_convolution.test.cpp
documentation_of: Src/Number/MultiplicativeGroupModPrime.hpp
layout: document
title: "\u7D20\u6570 $P$ \u3092\u6CD5\u3068\u3059\u308B\u4E57\u6CD5\u7FA4 $\\mathbb{F}_P^\\\
  times$"
---

## 概要

素数 $P$ に対し、乗法群 $\mathbb{F}_P^\times$ の原始根の探索と、各元の位数の計算を行います。

元 $x$ の **位数** とは、$x^d \equiv 1 \pmod P$ を満たす最小の正整数 $d$ です。位数が $P-1$ である元を **原始根** といいます。原始根 $g$ を一つ取ると、$g^0,g^1,\ldots,g^{P-2}$ を $P$ で割った余りには $1$ から $P-1$ までの整数がちょうど一度ずつ現れます。

## ライブラリの使い方

```cpp
zawa::MultiplicativeGroupModPrime<unsigned> group(7);
auto g = group.primitiveRoot(); // 3 または 5
group.order(g);                // 6
group.order(2);                // 3
group.pow(2, 3);               // 1
```

以下、$k$ を $P-1$ の相異なる素因数の個数とします。剰余乗算は $O(1)$ 時間で行えるとします。

#### コンストラクタ

```cpp
explicit MultiplicativeGroupModPrime(T P)
```

試し割りで $P-1$ を素因数分解し、結果を保持します。素数判定は行いません。

**制約**: $P$ は素数。型 `T` には `unsigned int` や `unsigned long long` などの符号なし整数型を使用してください。乗算の中間結果に `__uint128_t` を使用します。

**時間計算量**: $O(\sqrt P)$

**空間計算量**: $O(k+1)$

<br />

#### P

```cpp
T P() const noexcept
```

コンストラクタに渡した $P$ を返します。

**計算量**: $O(1)$

<br />

#### pow

```cpp
T pow(T a, T exp) const
```

$a^{\mathrm{exp}}$ を $P$ で割った余りを返します。指数が $0$ のときは $a$ によらず $1$ を返します。

**計算量**: $O(\log(\mathrm{exp}+2))$

<br />

#### primitiveRoot

```cpp
T primitiveRoot()
```

$P$ の原始根を一つ返します。最小とは限りません。二回目以降は初回と同じ値を返します。

**計算量**: 初回は候補を独立一様に選ぶと仮定して期待 $O\left(\frac{P-1}{\varphi(P-1)} k\log P\right)$、二回目以降は $O(1)$ です。ここで $\varphi$ はオイラーのトーシェント関数です。$P=2,998244353,1000000007$ の場合は初回も $O(1)$ です。

<br />

#### order

```cpp
T order(T x)
```

$x$ を $P$ で割った余りの位数を返します。事前に `primitiveRoot()` を呼ぶ必要はありません。

**制約**: $x \not\equiv 0 \pmod P$

**計算量**: $P>2$ のとき $O(\log P\log(k+1))$、$P=2$ のとき $O(1)$


#### factorize

```cpp
std::vector<zawa::Factorize<T>> factorize() const
```

$P-1$の素因数分解を返します。この素因数分解はコンストラクタの時点で行われており、単に計算済の`std::vector`を返す処理です。

## アルゴリズム

以下では $P>2$ とし、$P-1=\prod_{i=1}^k p_i^{e_i}$ と素因数分解します。

### 原始根の探索

元 $g$ の位数は $P-1$ の約数です。真の約数であれば、ある $i$ について $(P-1)/p_i$ の約数にもなります。従って、すべての $i$ について

$$
g^{(P-1)/p_i} \not\equiv 1 \pmod P
$$

が成り立つことが $g$ が原始根であるための必要十分条件です。

$1$ 以上 $P-1$ 以下の整数から候補を一様に選び、この条件を満たすまで繰り返します。原始根は $\varphi(P-1)$ 個あるので、独立に選ぶときの試行回数の期待値は $(P-1)/\varphi(P-1)$ です。

### 位数の計算

$x$ の位数を $d=\prod_{i=1}^k p_i^{f_i}$ とおきます。$q_i=p_i^{e_i}$ として $y_i=x^{(P-1)/q_i}$ を考えると、

$$
\operatorname{ord}(y_i)
=\frac{d}{\gcd(d,(P-1)/q_i)}
=p_i^{f_i}
$$

です。従って、$y_i$ が $1$ になるまで $p_i$ 乗を繰り返すと、その回数が $f_i$ になります。この部分に必要な剰余乗算の回数は全体で

$$
O\left(\sum_{i=1}^k f_i\log p_i\right)
=O(\log d)
=O(\log P)
$$

です。

残る問題は $y_1,\ldots,y_k$ をまとめて求めることです。葉に $q_1,\ldots,q_k$ を並べた高さ $O(\log(k+1))$ の二分木を用意し、各頂点 $v$ にその部分木に含まれる葉の積 $Q_v$ を持たせます。この木は初回の `order` の呼び出し時に構築し、以降は使い回します。

根に $x$ を置き、各頂点 $v$ に $x^{(P-1)/Q_v}$ が置かれるように上から順に値を伝えます。左右の子を $l,r$ とすると $Q_v=Q_lQ_r$ なので、左の子には親の値を $Q_r$ 乗したものを、右の子には親の値を $Q_l$ 乗したものを渡せばよいです。これで各葉に $y_i$ が得られます。

同じ深さの頂点は部分木が互いに素なので、その深さで累乗の指数に使う値の積は高々 $P-1$ です。従って一段あたりの剰余乗算は $O(\log P)$ 回で済み、全体の計算量は $O(\log P\log(k+1))$ となります。

## 更新履歴

- 2026/12/26: 実装。Library Checker の Mul Modp Convolution と AtCoder Beginner Contest 335 G で verify。(ドキュメントはAI生成)

