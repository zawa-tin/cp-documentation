---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Src/Sequence/InclusionExclusionTransform.hpp
    title: "\u5305\u9664\u5909\u63DB"
  - icon: ':heavy_check_mark:'
    path: Src/Sequence/SubsetTransform.hpp
    title: "Subset Zeta/Mobius Transform ( $U$ \u306E\u65B9\u3078\u96C6\u3081\u308B\
      \u3084\u3064 )"
  - icon: ':heavy_check_mark:'
    path: Src/Template/TypeAlias.hpp
    title: "\u6A19\u6E96\u30C7\u30FC\u30BF\u578B\u306E\u30A8\u30A4\u30EA\u30A2\u30B9"
  - icon: ':heavy_check_mark:'
    path: Src/Utility/BinarySearch.hpp
    title: "\u4E8C\u5206\u63A2\u7D22"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/aplusb
    links:
    - https://atcoder.jp/contests/abc487/submissions/81330770
    - https://atcoder.jp/contests/abc487/tasks/abc487_g
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"Test/AtCoder/abc487_g.test.cpp\"\n// #define PROBLEM \"\
    https://atcoder.jp/contests/abc487/tasks/abc487_g\"\n#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\
    \n/*\n * AtCoder Beginner Contest 487 G - D///v///s///ble\n * https://atcoder.jp/contests/abc487/submissions/81330770\n\
    \ */\n#line 2 \"Src/Utility/BinarySearch.hpp\"\n\n#line 2 \"Src/Template/TypeAlias.hpp\"\
    \n\n#include <cstdint>\n#include <cstddef>\n\nnamespace zawa {\n\nusing i16 =\
    \ std::int16_t;\nusing i32 = std::int32_t;\nusing i64 = std::int64_t;\nusing i128\
    \ = __int128_t;\n\nusing u8 = std::uint8_t;\nusing u16 = std::uint16_t;\nusing\
    \ u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\nusing usize = std::size_t;\n\
    \n} // namespace zawa\n#line 4 \"Src/Utility/BinarySearch.hpp\"\n\n#include <cmath>\n\
    #include <functional>\n#include <type_traits>\n#include <utility>\n\nnamespace\
    \ zawa {\n\nnamespace internal {\n\ntemplate <class T>\nT MidPoint(T a, T b) {\n\
    \    if (a > b) std::swap(a, b);\n    return a + ((b - a) >> 1);\n}\n\ntemplate\
    \ <class T>\nT Abs(T a, T b) {\n    return (a >= b ? a - b : b - a);\n}\n\n} //\
    \ namespace zawa::internal\n\ntemplate <class T, class Function>\nT BinarySearch(T\
    \ ok, T ng, const Function& f) {\n    static_assert(std::is_integral_v<T>, \"\
    T must be integral type\");\n    static_assert(std::is_convertible_v<Function,\
    \ std::function<bool(T)>>, \"f must be function bool(T)\");\n    while (internal::Abs(ok,\
    \ ng) > 1) {\n        T mid{ internal::MidPoint(ok, ng) };\n        (f(mid) ?\
    \ ok : ng) = mid;\n    }\n    return ok;\n}\n\ntemplate <class T, class Function>\n\
    T BinarySearch(T ok, T ng, const Function& f, u32 upperLimit) {\n    static_assert(std::is_signed_v<T>,\
    \ \"T must be signed arithmetic type\");\n    static_assert(std::is_convertible_v<Function,\
    \ std::function<bool(T)>>, \"f must be function bool(T)\");\n    for (u32 _{}\
    \ ; _ < upperLimit ; _++) {\n        T mid{ (ok + ng) / (T)2 };\n        (f(mid)\
    \ ? ok : ng) = mid;\n    }\n    return ok;\n}\n\n} // namespace zawa\n#line 2\
    \ \"Src/Sequence/InclusionExclusionTransform.hpp\"\n\n#line 2 \"Src/Sequence/SubsetTransform.hpp\"\
    \n\n#line 4 \"Src/Sequence/SubsetTransform.hpp\"\n\n#include <vector>\n\nnamespace\
    \ zawa {\n\ntemplate <class T>\nvoid SubsetZetaTransform(usize n, std::vector<T>&\
    \ a) {\n    for (usize i = 0 ; i < n ; i++)\n        for (usize b = 0 ; b < a.size()\
    \ ; b++)\n            if (b & (usize{1} << i))\n                a[b] += a[b ^\
    \ (usize{1} << i)];\n}\n\ntemplate <class T>\nvoid SubsetMobiusTransform(usize\
    \ n, std::vector<T>& a) {\n    for (usize i = 0 ; i < n ; i++)\n        for (usize\
    \ b = 0 ; b < a.size() ; b++)\n            if (b & (usize{1} << i))\n        \
    \        a[b] -= a[b ^ (usize{1} << i)];\n}\n\n} // namespace zawa\n#line 4 \"\
    Src/Sequence/InclusionExclusionTransform.hpp\"\n\n#include <bit>\n\nnamespace\
    \ zawa {\n\ntemplate <class T>\nvoid InclusionExclusionTransform(usize n,std::vector<T>&\
    \ a) {\n    if (a.size())\n        a[0]=0;\n    for (usize i = 1 ; i < a.size()\
    \ ; i++)\n        if (std::popcount(i)%2==0)\n            a[i]*=-1;\n    SubsetZetaTransform(n,a);\n\
    }\n\n} // namespace zawa\n#line 9 \"Test/AtCoder/abc487_g.test.cpp\"\n#include\
    \ <iostream>\n#include <numeric>\nusing namespace std;\nint main() {\n#ifdef ATCODER\n\
    \    cin.tie(0);\n    cout.tie(0);\n    ios::sync_with_stdio(0);\n    int N;\n\
    \    cin >> N;\n    vector<long long> A(N),B(N);\n    const long long INF=(long\
    \ long)4e18;\n    for (int i = 0 ; i < N ; i++) \n        cin >> A[i] >> B[i];\n\
    \    vector<long long> LCM(1<<N,1),sum(1<<N);\n    for (int b = 1 ; b < (1<<N)\
    \ ; b++) {\n        for (int i = 0 ; i < N and LCM[i] <= INF ; i++) \n       \
    \     if (b>>i&1) {\n                long long g=gcd(LCM[b],A[i]);\n         \
    \       LCM[b]/=g;\n                if (LCM[b]>INF/A[i])\n                   \
    \ LCM[b]=INF+1;\n                else\n                    LCM[b]*=A[i];\n   \
    \         }\n        for (int i = 0 ; i < N ; i++)\n            if (b>>i&1)\n\
    \                sum[b]+=B[i];\n    }\n    auto f=[&](long long x)->bool{\n  \
    \      vector<long long> dp(1<<N);\n        for (int i = 1 ; i < (1<<N) ; i++)\n\
    \            dp[i]=x/LCM[i];\n        zawa::InclusionExclusionTransform(N,dp);\n\
    \        for (int i = 1 ; i < (1<<N) ; i++)\n            if (sum[i]>dp[i])\n \
    \               return false;\n        return true;\n    };\n    long long ans=zawa::BinarySearch(INF,0LL,f);\n\
    \    cout << ans << '\\n';\n#else\n    int a,b;\n    cin >> a >> b;\n    cout\
    \ << a+b << '\\n';\n#endif\n}\n"
  code: "// #define PROBLEM \"https://atcoder.jp/contests/abc487/tasks/abc487_g\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n/*\n * AtCoder Beginner\
    \ Contest 487 G - D///v///s///ble\n * https://atcoder.jp/contests/abc487/submissions/81330770\n\
    \ */\n#include \"../../Src/Utility/BinarySearch.hpp\"\n#include \"../../Src/Sequence/InclusionExclusionTransform.hpp\"\
    \n#include <iostream>\n#include <numeric>\nusing namespace std;\nint main() {\n\
    #ifdef ATCODER\n    cin.tie(0);\n    cout.tie(0);\n    ios::sync_with_stdio(0);\n\
    \    int N;\n    cin >> N;\n    vector<long long> A(N),B(N);\n    const long long\
    \ INF=(long long)4e18;\n    for (int i = 0 ; i < N ; i++) \n        cin >> A[i]\
    \ >> B[i];\n    vector<long long> LCM(1<<N,1),sum(1<<N);\n    for (int b = 1 ;\
    \ b < (1<<N) ; b++) {\n        for (int i = 0 ; i < N and LCM[i] <= INF ; i++)\
    \ \n            if (b>>i&1) {\n                long long g=gcd(LCM[b],A[i]);\n\
    \                LCM[b]/=g;\n                if (LCM[b]>INF/A[i])\n          \
    \          LCM[b]=INF+1;\n                else\n                    LCM[b]*=A[i];\n\
    \            }\n        for (int i = 0 ; i < N ; i++)\n            if (b>>i&1)\n\
    \                sum[b]+=B[i];\n    }\n    auto f=[&](long long x)->bool{\n  \
    \      vector<long long> dp(1<<N);\n        for (int i = 1 ; i < (1<<N) ; i++)\n\
    \            dp[i]=x/LCM[i];\n        zawa::InclusionExclusionTransform(N,dp);\n\
    \        for (int i = 1 ; i < (1<<N) ; i++)\n            if (sum[i]>dp[i])\n \
    \               return false;\n        return true;\n    };\n    long long ans=zawa::BinarySearch(INF,0LL,f);\n\
    \    cout << ans << '\\n';\n#else\n    int a,b;\n    cin >> a >> b;\n    cout\
    \ << a+b << '\\n';\n#endif\n}\n"
  dependsOn:
  - Src/Utility/BinarySearch.hpp
  - Src/Template/TypeAlias.hpp
  - Src/Sequence/InclusionExclusionTransform.hpp
  - Src/Sequence/SubsetTransform.hpp
  isVerificationFile: true
  path: Test/AtCoder/abc487_g.test.cpp
  requiredBy: []
  timestamp: '2026-12-06 13:59:49+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Test/AtCoder/abc487_g.test.cpp
layout: document
redirect_from:
- /verify/Test/AtCoder/abc487_g.test.cpp
- /verify/Test/AtCoder/abc487_g.test.cpp.html
title: Test/AtCoder/abc487_g.test.cpp
---
