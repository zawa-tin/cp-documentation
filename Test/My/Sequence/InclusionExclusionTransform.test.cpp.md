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
  bundledCode: "#line 1 \"Test/My/Sequence/InclusionExclusionTransform.test.cpp\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#line 2 \"Src/Sequence/InclusionExclusionTransform.hpp\"\
    \n\n#line 2 \"Src/Sequence/SubsetTransform.hpp\"\n\n#line 2 \"Src/Template/TypeAlias.hpp\"\
    \n\n#include <cstdint>\n#include <cstddef>\n\nnamespace zawa {\n\nusing i16 =\
    \ std::int16_t;\nusing i32 = std::int32_t;\nusing i64 = std::int64_t;\nusing i128\
    \ = __int128_t;\n\nusing u8 = std::uint8_t;\nusing u16 = std::uint16_t;\nusing\
    \ u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\nusing usize = std::size_t;\n\
    \n} // namespace zawa\n#line 4 \"Src/Sequence/SubsetTransform.hpp\"\n\n#include\
    \ <vector>\n\nnamespace zawa {\n\ntemplate <class T>\nvoid SubsetZetaTransform(usize\
    \ n, std::vector<T>& a) {\n    for (usize i = 0 ; i < n ; i++)\n        for (usize\
    \ b = 0 ; b < a.size() ; b++)\n            if (b & (usize{1} << i))\n        \
    \        a[b] += a[b ^ (usize{1} << i)];\n}\n\ntemplate <class T>\nvoid SubsetMobiusTransform(usize\
    \ n, std::vector<T>& a) {\n    for (usize i = 0 ; i < n ; i++)\n        for (usize\
    \ b = 0 ; b < a.size() ; b++)\n            if (b & (usize{1} << i))\n        \
    \        a[b] -= a[b ^ (usize{1} << i)];\n}\n\n} // namespace zawa\n#line 4 \"\
    Src/Sequence/InclusionExclusionTransform.hpp\"\n\n#include <bit>\n\nnamespace\
    \ zawa {\n\ntemplate <class T>\nvoid InclusionExclusionTransform(usize n,std::vector<T>&\
    \ a) {\n    if (a.size())\n        a[0]=0;\n    for (usize i = 1 ; i < a.size()\
    \ ; i++)\n        if (std::popcount(i)%2==0)\n            a[i]*=-1;\n    SubsetZetaTransform(n,a);\n\
    }\n\n} // namespace zawa\n#line 4 \"Test/My/Sequence/InclusionExclusionTransform.test.cpp\"\
    \n\n#line 6 \"Test/My/Sequence/InclusionExclusionTransform.test.cpp\"\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\n#line 10 \"Test/My/Sequence/InclusionExclusionTransform.test.cpp\"\
    \n\nusing namespace std;\nusing namespace zawa;\n\n// using i64 = long long;\n\
    \nmt19937_64 mt{0x8f3f73b5cf1c9adeULL};\n\nvector<i64> NaiveInclusionExclusionTransform(int\
    \ n, const vector<i64>& a) {\n    const usize size = usize{1} << n;\n    assert(a.size()\
    \ == size);\n\n    vector<i64> result(size);\n    for (usize s = 1 ; s < size\
    \ ; s++) {\n        for (usize t = s ; t ; t = (t - 1) & s) {\n            if\
    \ (popcount(t) % 2 == 1)\n                result[s] += a[t];\n            else\n\
    \                result[s] -= a[t];\n        }\n    }\n    return result;\n}\n\
    \nvoid Check(int n) {\n    const usize size = usize{1} << n;\n    vector<i64>\
    \ original(size);\n    for (usize i = 1 ; i < size ; i++)\n        original[i]\
    \ = static_cast<i64>(mt() % 2000001) - 1000000;\n\n    vector<i64> transformed\
    \ = original;\n    InclusionExclusionTransform(n, transformed);\n\n    const vector<i64>\
    \ expected = NaiveInclusionExclusionTransform(n, original);\n    if (transformed\
    \ != expected) {\n        cerr << \"Mismatch with naive transform: n=\" << n <<\
    \ '\\n';\n        cerr << \"input: \";\n        for (i64 x : original)\n     \
    \       cerr << x << ' ';\n        cerr << \"\\nexpected: \";\n        for (i64\
    \ x : expected)\n            cerr << x << ' ';\n        cerr << \"\\nactual: \"\
    ;\n        for (i64 x : transformed)\n            cerr << x << ' ';\n        cerr\
    \ << '\\n';\n        assert(false);\n    }\n\n    InclusionExclusionTransform(n,\
    \ transformed);\n    if (transformed != original) {\n        cerr << \"Applying\
    \ the transform twice did not restore the input: n=\" << n << '\\n';\n       \
    \ cerr << \"input: \";\n        for (i64 x : original)\n            cerr << x\
    \ << ' ';\n        cerr << \"\\nafter two transforms: \";\n        for (i64 x\
    \ : transformed)\n            cerr << x << ' ';\n        cerr << '\\n';\n    \
    \    assert(false);\n    }\n}\n\nint main() {\n    for (int n = 0 ; n <= 8 ; n++)\n\
    \        for (int t = 0 ; t < 500 ; t++)\n            Check(n);\n\n    for (int\
    \ n = 9 ; n <= 14 ; n++) {\n        const int tests = mt() % 5 + 1;\n        for\
    \ (int t = 0 ; t < tests ; t++)\n            Check(n);\n    }\n\n    int a, b;\n\
    \    cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n\n#include \"\
    ../../../Src/Sequence/InclusionExclusionTransform.hpp\"\n\n#include <bit>\n#include\
    \ <cassert>\n#include <iostream>\n#include <random>\n#include <vector>\n\nusing\
    \ namespace std;\nusing namespace zawa;\n\n// using i64 = long long;\n\nmt19937_64\
    \ mt{0x8f3f73b5cf1c9adeULL};\n\nvector<i64> NaiveInclusionExclusionTransform(int\
    \ n, const vector<i64>& a) {\n    const usize size = usize{1} << n;\n    assert(a.size()\
    \ == size);\n\n    vector<i64> result(size);\n    for (usize s = 1 ; s < size\
    \ ; s++) {\n        for (usize t = s ; t ; t = (t - 1) & s) {\n            if\
    \ (popcount(t) % 2 == 1)\n                result[s] += a[t];\n            else\n\
    \                result[s] -= a[t];\n        }\n    }\n    return result;\n}\n\
    \nvoid Check(int n) {\n    const usize size = usize{1} << n;\n    vector<i64>\
    \ original(size);\n    for (usize i = 1 ; i < size ; i++)\n        original[i]\
    \ = static_cast<i64>(mt() % 2000001) - 1000000;\n\n    vector<i64> transformed\
    \ = original;\n    InclusionExclusionTransform(n, transformed);\n\n    const vector<i64>\
    \ expected = NaiveInclusionExclusionTransform(n, original);\n    if (transformed\
    \ != expected) {\n        cerr << \"Mismatch with naive transform: n=\" << n <<\
    \ '\\n';\n        cerr << \"input: \";\n        for (i64 x : original)\n     \
    \       cerr << x << ' ';\n        cerr << \"\\nexpected: \";\n        for (i64\
    \ x : expected)\n            cerr << x << ' ';\n        cerr << \"\\nactual: \"\
    ;\n        for (i64 x : transformed)\n            cerr << x << ' ';\n        cerr\
    \ << '\\n';\n        assert(false);\n    }\n\n    InclusionExclusionTransform(n,\
    \ transformed);\n    if (transformed != original) {\n        cerr << \"Applying\
    \ the transform twice did not restore the input: n=\" << n << '\\n';\n       \
    \ cerr << \"input: \";\n        for (i64 x : original)\n            cerr << x\
    \ << ' ';\n        cerr << \"\\nafter two transforms: \";\n        for (i64 x\
    \ : transformed)\n            cerr << x << ' ';\n        cerr << '\\n';\n    \
    \    assert(false);\n    }\n}\n\nint main() {\n    for (int n = 0 ; n <= 8 ; n++)\n\
    \        for (int t = 0 ; t < 500 ; t++)\n            Check(n);\n\n    for (int\
    \ n = 9 ; n <= 14 ; n++) {\n        const int tests = mt() % 5 + 1;\n        for\
    \ (int t = 0 ; t < tests ; t++)\n            Check(n);\n    }\n\n    int a, b;\n\
    \    cin >> a >> b;\n    cout << a + b << '\\n';\n}\n"
  dependsOn:
  - Src/Sequence/InclusionExclusionTransform.hpp
  - Src/Sequence/SubsetTransform.hpp
  - Src/Template/TypeAlias.hpp
  isVerificationFile: true
  path: Test/My/Sequence/InclusionExclusionTransform.test.cpp
  requiredBy: []
  timestamp: '2026-12-06 13:57:31+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Test/My/Sequence/InclusionExclusionTransform.test.cpp
layout: document
redirect_from:
- /verify/Test/My/Sequence/InclusionExclusionTransform.test.cpp
- /verify/Test/My/Sequence/InclusionExclusionTransform.test.cpp.html
title: Test/My/Sequence/InclusionExclusionTransform.test.cpp
---
