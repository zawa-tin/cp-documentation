---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Src/Number/MultiplicativeGroupModPrime.hpp
    title: "\u7D20\u6570 $P$ \u3092\u6CD5\u3068\u3059\u308B\u4E57\u6CD5\u7FA4 $\\\
      mathbb{F}_P^\\times$"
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
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://atcoder.jp/contests/abc335/submissions/81660278
    - https://atcoder.jp/contests/abc335/tasks/abc335_g
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"Test/AtCoder/abc335_g.test.cpp\"\n// #define PROBLEM \"\
    https://atcoder.jp/contests/abc335/tasks/abc335_g\"\n#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\
    \n/*\n * AtCoder Beginner Contest 335 G - Discrete Logarithm Problems\n * https://atcoder.jp/contests/abc335/submissions/81660278\n\
    \ */\n#line 2 \"Src/Number/MultiplicativeGroupModPrime.hpp\"\n\n#line 2 \"Src/Number/PrimeFactorize.hpp\"\
    \n\n#line 2 \"Src/Template/TypeAlias.hpp\"\n\n#include <cstdint>\n#include <cstddef>\n\
    \nnamespace zawa {\n\nusing i16 = std::int16_t;\nusing i32 = std::int32_t;\nusing\
    \ i64 = std::int64_t;\nusing i128 = __int128_t;\n\nusing u8 = std::uint8_t;\n\
    using u16 = std::uint16_t;\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    \nusing usize = std::size_t;\n\n} // namespace zawa\n#line 2 \"Src/Number/PrimeFactor.hpp\"\
    \n\n#line 4 \"Src/Number/PrimeFactor.hpp\"\n\n#include <type_traits>\n\nnamespace\
    \ zawa {\n\ntemplate <class T>\nclass PrimeFactor {\n    static_assert(std::is_unsigned_v<T>,\
    \ \"T must be unsigned integer\");\nprivate:\n    T factor_{};\n    u32 exponent_{};\n\
    \npublic: \n    PrimeFactor() = default;\n\n    PrimeFactor(T factor, u32 exponent)\
    \ : factor_{factor}, exponent_{exponent} {}\n\n    inline T factor() const noexcept\
    \ {\n        return factor_;\n    }\n\n    inline u32 exponent() const noexcept\
    \ {\n        return exponent_;\n    }\n\n    friend bool operator<(const PrimeFactor<T>&\
    \ lhs, const PrimeFactor<T>& rhs) {\n        return lhs.factor() != rhs.factor()\
    \ ?\n            lhs.factor() < rhs.factor() :\n            lhs.exponent() < rhs.exponent();\n\
    \    }\n\n    friend bool operator>(const PrimeFactor<T>& lhs, const PrimeFactor<T>&\
    \ rhs) {\n        return lhs.factor() != rhs.factor() ?\n            lhs.factor()\
    \ > rhs.factor() :\n            lhs.exponent() > rhs.exponent();\n    }\n};\n\n\
    } // namespace zawa\n#line 5 \"Src/Number/PrimeFactorize.hpp\"\n\n#include <cassert>\n\
    #line 8 \"Src/Number/PrimeFactorize.hpp\"\n#include <utility>\n#include <vector>\n\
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
    \ zawa\n#line 8 \"Test/AtCoder/abc335_g.test.cpp\"\n#include<algorithm>\n#include<iostream>\n\
    #line 11 \"Test/AtCoder/abc335_g.test.cpp\"\nusing namespace std;\nint main(){\n\
    #ifdef ATCODER\n    cin.tie(0);\n    cout.tie(0);\n    ios::sync_with_stdio(0);\n\
    \    int N;\n    long long P;\n    cin>>N>>P;\n    vector<long long> ds;\n   \
    \ for (long long p=P-1,i=1;i*i<=p;i++)\n        if (p%i==0){\n            ds.push_back(i);\n\
    \            if(i*i<p)\n                ds.push_back(p/i);\n        }\n    ranges::sort(ds);\n\
    \    zawa::MultiplicativeGroupModPrime<unsigned long long> M(P);\n    vector<int>cnt(ssize(ds));\n\
    \    while(N--){\n        long long a;\n        cin>>a;\n        long long ord=M.order(a);\n\
    \        auto it=ranges::lower_bound(ds,ord);\n        assert(it!=ds.end());\n\
    \        // cerr<<ds[it-ds.begin()]<<endl;\n        cnt[it-ds.begin()]++;\n  \
    \  }\n    vector<int> zeta=cnt;\n    for (auto d:M.factorize())\n        for (int\
    \ i=0;i<ssize(ds);i++){\n            long long v=ds[i]*d.factor();\n         \
    \   auto it=ranges::lower_bound(ds,v);\n            if(it==ds.end()or *it!=v)\n\
    \                continue;\n            zeta[it-ds.begin()]+=zeta[i];\n      \
    \  }\n    long long ans=0;\n    for (int i=0;i<ssize(ds);i++)\n        ans+=(long\
    \ long)cnt[i]*zeta[i];\n    cout<<ans<<'\\n';\n#else\n    int a,b;\n    cin>>a>>b;\n\
    \    cout<<a+b<<'\\n';\n#endif\n}\n"
  code: "// #define PROBLEM \"https://atcoder.jp/contests/abc335/tasks/abc335_g\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n/*\n * AtCoder Beginner\
    \ Contest 335 G - Discrete Logarithm Problems\n * https://atcoder.jp/contests/abc335/submissions/81660278\n\
    \ */\n#include\"../../Src/Number/MultiplicativeGroupModPrime.hpp\"\n#include<algorithm>\n\
    #include<iostream>\n#include<vector>\nusing namespace std;\nint main(){\n#ifdef\
    \ ATCODER\n    cin.tie(0);\n    cout.tie(0);\n    ios::sync_with_stdio(0);\n \
    \   int N;\n    long long P;\n    cin>>N>>P;\n    vector<long long> ds;\n    for\
    \ (long long p=P-1,i=1;i*i<=p;i++)\n        if (p%i==0){\n            ds.push_back(i);\n\
    \            if(i*i<p)\n                ds.push_back(p/i);\n        }\n    ranges::sort(ds);\n\
    \    zawa::MultiplicativeGroupModPrime<unsigned long long> M(P);\n    vector<int>cnt(ssize(ds));\n\
    \    while(N--){\n        long long a;\n        cin>>a;\n        long long ord=M.order(a);\n\
    \        auto it=ranges::lower_bound(ds,ord);\n        assert(it!=ds.end());\n\
    \        // cerr<<ds[it-ds.begin()]<<endl;\n        cnt[it-ds.begin()]++;\n  \
    \  }\n    vector<int> zeta=cnt;\n    for (auto d:M.factorize())\n        for (int\
    \ i=0;i<ssize(ds);i++){\n            long long v=ds[i]*d.factor();\n         \
    \   auto it=ranges::lower_bound(ds,v);\n            if(it==ds.end()or *it!=v)\n\
    \                continue;\n            zeta[it-ds.begin()]+=zeta[i];\n      \
    \  }\n    long long ans=0;\n    for (int i=0;i<ssize(ds);i++)\n        ans+=(long\
    \ long)cnt[i]*zeta[i];\n    cout<<ans<<'\\n';\n#else\n    int a,b;\n    cin>>a>>b;\n\
    \    cout<<a+b<<'\\n';\n#endif\n}\n"
  dependsOn:
  - Src/Number/MultiplicativeGroupModPrime.hpp
  - Src/Number/PrimeFactorize.hpp
  - Src/Template/TypeAlias.hpp
  - Src/Number/PrimeFactor.hpp
  isVerificationFile: true
  path: Test/AtCoder/abc335_g.test.cpp
  requiredBy: []
  timestamp: '2026-12-26 01:43:02+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Test/AtCoder/abc335_g.test.cpp
layout: document
redirect_from:
- /verify/Test/AtCoder/abc335_g.test.cpp
- /verify/Test/AtCoder/abc335_g.test.cpp.html
title: Test/AtCoder/abc335_g.test.cpp
---
