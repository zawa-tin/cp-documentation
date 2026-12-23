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
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"Test/My/Sequence/SubsetSum.test.cpp\"\n#define PROBLEM \"\
    https://judge.yosupo.jp/problem/aplusb\"\n\n#line 2 \"Src/Sequence/SubsetSum.hpp\"\
    \n\n#line 2 \"Src/Template/TypeAlias.hpp\"\n\n#include <cstdint>\n#include <cstddef>\n\
    \nnamespace zawa {\n\nusing i16 = std::int16_t;\nusing i32 = std::int32_t;\nusing\
    \ i64 = std::int64_t;\nusing i128 = __int128_t;\n\nusing u8 = std::uint8_t;\n\
    using u16 = std::uint16_t;\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    \nusing usize = std::size_t;\n\n} // namespace zawa\n#line 4 \"Src/Sequence/SubsetSum.hpp\"\
    \n\n#include <algorithm>\n#include <concepts>\n#include <cassert>\n#include <iterator>\n\
    #include <numeric>\n#include <optional>\n#include <utility>\n#include <vector>\n\
    \nnamespace zawa {\n\ntemplate <std::signed_integral T>\nclass SubsetSum {\npublic:\n\
    \n    SubsetSum() : m_pos{0},m_neg{0},m_nonzero{-1},m_a{},m_dp(1),m_ep(1),m_latest{0},m_next{}\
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
    \      m_a.push_back(x);\n    }\n};\n\n} // namespace zawa\n#line 4 \"Test/My/Sequence/SubsetSum.test.cpp\"\
    \n\n#line 6 \"Test/My/Sequence/SubsetSum.test.cpp\"\n#include <cstdlib>\n#include\
    \ <iostream>\n#include <random>\n#line 10 \"Test/My/Sequence/SubsetSum.test.cpp\"\
    \n\nusing namespace std;\nusing namespace zawa;\n\nvoid Check(const vector<int>&\
    \ a) {\n    int s = 0;\n    for (int x : a)\n        s += abs(x);\n\n    // dp[s\
    \ + t] is the first prefix length that can make t.\n    vector<int> dp(2 * s +\
    \ 1, -1);\n    dp[s] = 0;\n    SubsetSum<int> online;\n    auto check = [&](const\
    \ SubsetSum<int>& solver, int n, bool recover) {\n        for (int t = -s - 1\
    \ ; t <= s + 1 ; t++) {\n            const int expected = abs(t) > s ? -1 : dp[s\
    \ + t];\n            auto fail = [&](const char* reason) {\n                cerr\
    \ << reason << \" n=\" << n << \" t=\" << t\n                     << \" expected=\"\
    \ << expected << \" actual=\" << solver[t] << '\\n';\n                for (int\
    \ x : a)\n                    cerr << x << ' ';\n                cerr << '\\n';\n\
    \                abort();\n            };\n            if (solver[t] != expected\
    \ or solver.can(t) != (expected != -1))\n                fail(\"DP mismatch\"\
    );\n            if (!recover)\n                continue;\n            const auto\
    \ res = solver.recover(t);\n            if (res.has_value() != (expected != -1))\n\
    \                fail(\"Recovery availability mismatch\");\n            if (!res)\n\
    \                continue;\n            int sum = 0, prev = -1;\n            for\
    \ (int i : *res) {\n                if (i <= prev or i >= n)\n               \
    \     fail(\"Invalid index\");\n                sum += a[i];\n               \
    \ prev = i;\n            }\n            if (sum != t or prev + 1 != expected)\n\
    \                fail(\"Invalid subsequence\");\n        }\n    };\n\n    const\
    \ int n = static_cast<int>(a.size());\n    check(online, 0, n == 0);\n    for\
    \ (int i = 0 ; i < n ; i++) {\n        auto next = dp;\n        for (int j = 0\
    \ ; j <= 2 * s ; j++) {\n            if (dp[j] != -1 and next[j + a[i]] == -1)\n\
    \                next[j + a[i]] = i + 1;\n        }\n        dp.swap(next);\n\
    \        online.add(a[i]);\n        check(online, i + 1, i + 1 == n);\n    }\n\
    \    check(SubsetSum<int>(a), n, true);\n}\n\nvoid StressTest(int maxN, int maxS,\
    \ mt19937& mt) {\n    for (int test = 0 ; test < 100 ; test++) {\n        const\
    \ int n = test % 10 == 0 ? maxN : uniform_int_distribution<int>(1, maxN)(mt);\n\
    \        const int s = test % 10 == 0 ? maxS : uniform_int_distribution<int>(0,\
    \ maxS)(mt);\n        // Randomly partition s into n nonnegative parts, allowing\
    \ zeros.\n        vector<int> cuts{0, s};\n        for (int i = 1 ; i < n ; i++)\n\
    \            cuts.push_back(uniform_int_distribution<int>(0, s)(mt));\n      \
    \  ranges::sort(cuts);\n        vector<int> a(n);\n        for (int i = 0 ; i\
    \ < n ; i++) {\n            a[i] = cuts[i + 1] - cuts[i];\n            if (mt()\
    \ % 2)\n                a[i] = -a[i];\n        }\n        Check(a);\n    }\n}\n\
    \nint main() {\n    Check({});\n    Check({0, 0, 0});\n    Check({0, -3, 0, -3,\
    \ 3, 0});\n    Check({1, 1});\n    Check({-1, -1});\n    mt19937 mt{221};\n  \
    \  StressTest(10, 25, mt);\n    StressTest(100, 1000, mt);\n\n    int a, b;\n\
    \    cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../../Src/Sequence/SubsetSum.hpp\"\n\n#include <algorithm>\n#include <cstdlib>\n\
    #include <iostream>\n#include <random>\n#include <vector>\n\nusing namespace std;\n\
    using namespace zawa;\n\nvoid Check(const vector<int>& a) {\n    int s = 0;\n\
    \    for (int x : a)\n        s += abs(x);\n\n    // dp[s + t] is the first prefix\
    \ length that can make t.\n    vector<int> dp(2 * s + 1, -1);\n    dp[s] = 0;\n\
    \    SubsetSum<int> online;\n    auto check = [&](const SubsetSum<int>& solver,\
    \ int n, bool recover) {\n        for (int t = -s - 1 ; t <= s + 1 ; t++) {\n\
    \            const int expected = abs(t) > s ? -1 : dp[s + t];\n            auto\
    \ fail = [&](const char* reason) {\n                cerr << reason << \" n=\"\
    \ << n << \" t=\" << t\n                     << \" expected=\" << expected <<\
    \ \" actual=\" << solver[t] << '\\n';\n                for (int x : a)\n     \
    \               cerr << x << ' ';\n                cerr << '\\n';\n          \
    \      abort();\n            };\n            if (solver[t] != expected or solver.can(t)\
    \ != (expected != -1))\n                fail(\"DP mismatch\");\n            if\
    \ (!recover)\n                continue;\n            const auto res = solver.recover(t);\n\
    \            if (res.has_value() != (expected != -1))\n                fail(\"\
    Recovery availability mismatch\");\n            if (!res)\n                continue;\n\
    \            int sum = 0, prev = -1;\n            for (int i : *res) {\n     \
    \           if (i <= prev or i >= n)\n                    fail(\"Invalid index\"\
    );\n                sum += a[i];\n                prev = i;\n            }\n \
    \           if (sum != t or prev + 1 != expected)\n                fail(\"Invalid\
    \ subsequence\");\n        }\n    };\n\n    const int n = static_cast<int>(a.size());\n\
    \    check(online, 0, n == 0);\n    for (int i = 0 ; i < n ; i++) {\n        auto\
    \ next = dp;\n        for (int j = 0 ; j <= 2 * s ; j++) {\n            if (dp[j]\
    \ != -1 and next[j + a[i]] == -1)\n                next[j + a[i]] = i + 1;\n \
    \       }\n        dp.swap(next);\n        online.add(a[i]);\n        check(online,\
    \ i + 1, i + 1 == n);\n    }\n    check(SubsetSum<int>(a), n, true);\n}\n\nvoid\
    \ StressTest(int maxN, int maxS, mt19937& mt) {\n    for (int test = 0 ; test\
    \ < 100 ; test++) {\n        const int n = test % 10 == 0 ? maxN : uniform_int_distribution<int>(1,\
    \ maxN)(mt);\n        const int s = test % 10 == 0 ? maxS : uniform_int_distribution<int>(0,\
    \ maxS)(mt);\n        // Randomly partition s into n nonnegative parts, allowing\
    \ zeros.\n        vector<int> cuts{0, s};\n        for (int i = 1 ; i < n ; i++)\n\
    \            cuts.push_back(uniform_int_distribution<int>(0, s)(mt));\n      \
    \  ranges::sort(cuts);\n        vector<int> a(n);\n        for (int i = 0 ; i\
    \ < n ; i++) {\n            a[i] = cuts[i + 1] - cuts[i];\n            if (mt()\
    \ % 2)\n                a[i] = -a[i];\n        }\n        Check(a);\n    }\n}\n\
    \nint main() {\n    Check({});\n    Check({0, 0, 0});\n    Check({0, -3, 0, -3,\
    \ 3, 0});\n    Check({1, 1});\n    Check({-1, -1});\n    mt19937 mt{221};\n  \
    \  StressTest(10, 25, mt);\n    StressTest(100, 1000, mt);\n\n    int a, b;\n\
    \    cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  dependsOn:
  - Src/Sequence/SubsetSum.hpp
  - Src/Template/TypeAlias.hpp
  isVerificationFile: true
  path: Test/My/Sequence/SubsetSum.test.cpp
  requiredBy: []
  timestamp: '2026-12-23 19:24:12+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Test/My/Sequence/SubsetSum.test.cpp
layout: document
redirect_from:
- /verify/Test/My/Sequence/SubsetSum.test.cpp
- /verify/Test/My/Sequence/SubsetSum.test.cpp.html
title: Test/My/Sequence/SubsetSum.test.cpp
---
