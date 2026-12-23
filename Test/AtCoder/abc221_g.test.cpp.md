---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Src/Sequence/SubsetSum.hpp
    title: "\u90E8\u5206\u548C\u554F\u984C (Subset Sum)"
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
    - https://atcoder.jp/contests/abc221/submissions/81632891
    - https://atcoder.jp/contests/abc221/tasks/abc221_g
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"Test/AtCoder/abc221_g.test.cpp\"\n// #define PROBLEM \"\
    https://atcoder.jp/contests/abc221/tasks/abc221_g\"\n#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\
    \n/*\n * AtCoder Beginner Contest 221 G- Jumping sequence\n * https://atcoder.jp/contests/abc221/submissions/81632891\n\
    \ */\n#line 2 \"Src/Sequence/SubsetSum.hpp\"\n\n#line 2 \"Src/Template/TypeAlias.hpp\"\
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
    \      m_a.push_back(x);\n    }\n};\n\n} // namespace zawa\n#line 8 \"Test/AtCoder/abc221_g.test.cpp\"\
    \n#include <iostream>\nusing namespace std;\nint main() {\n#ifdef ATCODER\n  \
    \  cin.tie(0);\n    cout.tie(0);\n    ios::sync_with_stdio(0);\n    int N,A,B;\n\
    \    cin>>N>>A>>B; \n    vector<int> D(N);\n    int s=0;\n    for (auto& x : D)\
    \ {\n        cin>>x;\n        s+=x;\n        x*=2;\n    }\n    zawa::SubsetSum<int>\
    \ solver{D};\n    auto get=[&](int val)->vector<bool>{\n        auto vec=solver.recover(val);\n\
    \        if (!vec) {\n            cout << \"No\\n\";\n            exit(0);\n \
    \       }\n        vector<bool> res(N);\n        for (int i : *vec)\n        \
    \    res[i]=1;\n        return res;\n    };\n    auto plus=get(A+B+s),minus=get(A-B+s);\
    \ \n    cout << \"Yes\\n\";\n    for (int i = 0 ; i < N ; i++) {\n        if (plus[i]\
    \ and minus[i])\n            cout << 'R';\n        else if (plus[i] and !minus[i])\n\
    \            cout << 'U';\n        else if (!plus[i] and minus[i])\n         \
    \   cout << 'D';\n        else\n            cout << 'L';\n    }\n    cout << '\\\
    n';\n#else\n    int a,b;\n    cin>>a>>b;\n    cout<<a+b<<'\\n';\n#endif\n}\n"
  code: "// #define PROBLEM \"https://atcoder.jp/contests/abc221/tasks/abc221_g\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n/*\n * AtCoder Beginner\
    \ Contest 221 G- Jumping sequence\n * https://atcoder.jp/contests/abc221/submissions/81632891\n\
    \ */\n#include \"../../Src/Sequence/SubsetSum.hpp\"\n#include <iostream>\nusing\
    \ namespace std;\nint main() {\n#ifdef ATCODER\n    cin.tie(0);\n    cout.tie(0);\n\
    \    ios::sync_with_stdio(0);\n    int N,A,B;\n    cin>>N>>A>>B; \n    vector<int>\
    \ D(N);\n    int s=0;\n    for (auto& x : D) {\n        cin>>x;\n        s+=x;\n\
    \        x*=2;\n    }\n    zawa::SubsetSum<int> solver{D};\n    auto get=[&](int\
    \ val)->vector<bool>{\n        auto vec=solver.recover(val);\n        if (!vec)\
    \ {\n            cout << \"No\\n\";\n            exit(0);\n        }\n       \
    \ vector<bool> res(N);\n        for (int i : *vec)\n            res[i]=1;\n  \
    \      return res;\n    };\n    auto plus=get(A+B+s),minus=get(A-B+s); \n    cout\
    \ << \"Yes\\n\";\n    for (int i = 0 ; i < N ; i++) {\n        if (plus[i] and\
    \ minus[i])\n            cout << 'R';\n        else if (plus[i] and !minus[i])\n\
    \            cout << 'U';\n        else if (!plus[i] and minus[i])\n         \
    \   cout << 'D';\n        else\n            cout << 'L';\n    }\n    cout << '\\\
    n';\n#else\n    int a,b;\n    cin>>a>>b;\n    cout<<a+b<<'\\n';\n#endif\n}\n"
  dependsOn:
  - Src/Sequence/SubsetSum.hpp
  - Src/Template/TypeAlias.hpp
  isVerificationFile: true
  path: Test/AtCoder/abc221_g.test.cpp
  requiredBy: []
  timestamp: '2026-12-23 19:24:12+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Test/AtCoder/abc221_g.test.cpp
layout: document
redirect_from:
- /verify/Test/AtCoder/abc221_g.test.cpp
- /verify/Test/AtCoder/abc221_g.test.cpp.html
title: Test/AtCoder/abc221_g.test.cpp
---
