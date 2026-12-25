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
    PROBLEM: https://judge.yosupo.jp/problem/mul_modp_convolution
    links:
    - https://judge.yosupo.jp/problem/mul_modp_convolution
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
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/mul_modp_convolution\"\n\
    #include \"../../Src/Number/MultiplicativeGroupModPrime.hpp\"\n#include \"atcoder/modint\"\
    \n#include \"atcoder/convolution\"\n#include <iostream>\n#include <vector>\nusing\
    \ namespace std;\nusing mint=atcoder::modint998244353;\nint main(){\n    cin.tie(0);\n\
    \    cout.tie(0);\n    ios::sync_with_stdio(0);\n    int P;\n    cin>>P;\n   \
    \ vector<mint> A(P),B(P);\n    mint SA=0,SB=0;\n    for (auto& a:A){\n       \
    \ int x;\n        cin>>x;\n        a=mint::raw(x);\n        SA+=a;\n    }\n  \
    \  for (auto& a:B){\n        int x;\n        cin>>x;\n        a=mint::raw(x);\n\
    \        SB+=a;\n    }\n    const int g=zawa::MultiplicativeGroupModPrime<unsigned>(P).primitiveRoot();\n\
    \    vector<int> IDX(P,-1);\n    for (int i=0,j=1;i<P-1;i++){\n        assert(IDX[j]==-1);\n\
    \        IDX[j]=i;\n        j=(long long)j*g%P;\n    }\n    vector<mint> AA(P),BB(P);\n\
    \    for (int i=1;i<P;i++){\n        AA[IDX[i]]=A[i];\n        BB[IDX[i]]=B[i];\n\
    \    }\n    auto conv=atcoder::convolution(AA,BB);\n    vector<mint> C(P);\n \
    \   for (int i=0,j=1;i<ssize(conv);i++){\n        C[j]+=conv[i];\n        j=(long\
    \ long)j*g%P;\n    }\n    C[0]+=A[0]*SB+SA*B[0]-A[0]*B[0];\n    for(int i=0;i<P;i++)\n\
    \        cout<<C[i].val()<<(i+1==P?'\\n':' ');\n}\n"
  dependsOn:
  - Src/Number/MultiplicativeGroupModPrime.hpp
  - Src/Number/PrimeFactorize.hpp
  - Src/Template/TypeAlias.hpp
  - Src/Number/PrimeFactor.hpp
  isVerificationFile: true
  path: Test/LC/mul_modp_convolution.test.cpp
  requiredBy: []
  timestamp: '2026-12-26 01:36:34+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Test/LC/mul_modp_convolution.test.cpp
layout: document
redirect_from:
- /verify/Test/LC/mul_modp_convolution.test.cpp
- /verify/Test/LC/mul_modp_convolution.test.cpp.html
title: Test/LC/mul_modp_convolution.test.cpp
---
