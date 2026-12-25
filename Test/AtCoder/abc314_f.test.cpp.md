---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp
    title: "DSU \u306E\u30DE\u30FC\u30B8\u904E\u7A0B\u306E\u6728"
  - icon: ':heavy_check_mark:'
    path: Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
    title: Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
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
    - https://atcoder.jp/contests/abc314/submissions/81503711
    - https://atcoder.jp/contests/abc314/tasks/abc314_f
    - https://judge.yosupo.jp/problem/aplusb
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
    )\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt: atcoder/modint:\
    \ line -1: no such header\n"
  code: "// #define PROBLEM \"https://atcoder.jp/contests/abc314/tasks/abc314_f\"\n\
    #define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n/*\n * AtCoder Beginner\
    \ Contest 314 F - A Certain Game\n * https://atcoder.jp/contests/abc314/submissions/81503711\n\
    \ */\n#include \"../../Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp\"\n\
    #include <cassert>\n#include <iostream>\n#include <vector>\n#include \"atcoder/modint\"\
    \nusing mint=atcoder::modint998244353;\nusing namespace std;\nint main() {\n#ifdef\
    \ ATCODER\n    cin.tie(0);\n    cout.tie(0);\n    ios::sync_with_stdio(0);\n \
    \   int N;\n    cin >> N;\n    zawa::DSUMergeTree T(N);\n    vector<int> sz(N,1);\n\
    \    auto merge=[&](int nd,int lch,int rch)->void{\n        assert(lch!=rch);\n\
    \        while (nd>=ssize(sz))\n            sz.push_back(0);\n        sz[nd]=sz[lch]+sz[rch];\n\
    \    };\n    for (int i = 0 ; i < N - 1 ; i++) {\n        int p,q;\n        cin\
    \ >> p >> q;\n        p--; q--;\n        T.merge(p,q,merge);\n    }\n    vector<mint>\
    \ dp(ssize(sz));\n    T.topDown([&](int v){\n                if (v<N)\n      \
    \              return;\n                int l=T.left(v),r=T.right(v);\n      \
    \          assert(l!=r);\n                const mint inv=mint::raw(sz[l]+sz[r]).inv();\n\
    \                dp[l]=dp[v]+mint::raw(sz[l])*inv;\n                dp[r]=dp[v]+mint::raw(sz[r])*inv;\n\
    \            });\n    for (int i = 0 ; i < N ; i++)\n        cout << dp[i].val()\
    \ << (i+1==N?'\\n':' ');\n#else\n    int a,b;\n    cin >> a >> b;\n    cout <<\
    \ a+b << '\\n';\n#endif\n}\n"
  dependsOn:
  - Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp
  - Src/Template/TypeAlias.hpp
  - Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
  isVerificationFile: true
  path: Test/AtCoder/abc314_f.test.cpp
  requiredBy: []
  timestamp: '2026-12-15 19:49:43+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Test/AtCoder/abc314_f.test.cpp
layout: document
redirect_from:
- /verify/Test/AtCoder/abc314_f.test.cpp
- /verify/Test/AtCoder/abc314_f.test.cpp.html
title: Test/AtCoder/abc314_f.test.cpp
---
