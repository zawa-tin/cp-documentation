---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Src/Graph/Tree/FrequencyTableOfTreeDistance.hpp
    title: "Frequency Table of Tree Distance (\u6728\u306E\u8DDD\u96E2\u306E\u5EA6\
      \u6570\u5206\u5E03)"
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
    PROBLEM: https://judge.yosupo.jp/problem/frequency_table_of_tree_distance
    links:
    - https://judge.yosupo.jp/problem/frequency_table_of_tree_distance
  bundledCode: "Traceback (most recent call last):\n  File \"/opt/hostedtoolcache/Python/3.12.16/x64/lib/python3.12/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/opt/hostedtoolcache/Python/3.12.16/x64/lib/python3.12/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n  File \"/opt/hostedtoolcache/Python/3.12.16/x64/lib/python3.12/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \  File \"/opt/hostedtoolcache/Python/3.12.16/x64/lib/python3.12/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \                ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n \
    \ File \"/opt/hostedtoolcache/Python/3.12.16/x64/lib/python3.12/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 260, in _resolve\n    raise BundleErrorAt(path, -1, \"no such header\"\
    )\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt: atcoder/convolution.hpp:\
    \ line -1: no such header\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/frequency_table_of_tree_distance\"\
    \n#include \"../../Src/Graph/Tree/FrequencyTableOfTreeDistance.hpp\"\n#include\
    \ <iostream>\n#include <vector>\nusing namespace std;\nint main() {\n    cin.tie(0);\n\
    \    cout.tie(0);\n    ios::sync_with_stdio(0);\n    int N;\n    cin>>N;\n   \
    \ vector<vector<int>>G(N);\n    for(int i=0;i+1<N;i++){\n        int u,v;\n  \
    \      cin>>u>>v;\n        G[u].push_back(v);\n        G[v].push_back(u);\n  \
    \  }\n    auto ans=zawa::FrequencyTableOfTreeDistance(G);\n    for(int i=1;i<N;i++)\n\
    \        cout<<ans[i]<<(i+1==N?'\\n':' ');\n}\n"
  dependsOn:
  - Src/Graph/Tree/FrequencyTableOfTreeDistance.hpp
  - Src/Template/TypeAlias.hpp
  isVerificationFile: true
  path: Test/LC/frequency_table_of_tree_distance.test.cpp
  requiredBy: []
  timestamp: '2026-12-29 21:15:39+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Test/LC/frequency_table_of_tree_distance.test.cpp
layout: document
redirect_from:
- /verify/Test/LC/frequency_table_of_tree_distance.test.cpp
- /verify/Test/LC/frequency_table_of_tree_distance.test.cpp.html
title: Test/LC/frequency_table_of_tree_distance.test.cpp
---
