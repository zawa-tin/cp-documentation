---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Src/Sequence/SubsetTransform.hpp
    title: "Subset Zeta/Mobius Transform ( $U$ \u306E\u65B9\u3078\u96C6\u3081\u308B\
      \u3084\u3064 )"
  - icon: ':heavy_check_mark:'
    path: Src/Template/TypeAlias.hpp
    title: "\u6A19\u6E96\u30C7\u30FC\u30BF\u578B\u306E\u30A8\u30A4\u30EA\u30A2\u30B9"
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/abc487_g.test.cpp
    title: Test/AtCoder/abc487_g.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/My/Sequence/InclusionExclusionTransform.test.cpp
    title: Test/My/Sequence/InclusionExclusionTransform.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Src/Sequence/InclusionExclusionTransform.hpp\"\n\n#line\
    \ 2 \"Src/Sequence/SubsetTransform.hpp\"\n\n#line 2 \"Src/Template/TypeAlias.hpp\"\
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
    }\n\n} // namespace zawa\n"
  code: "#pragma once\n\n#include \"SubsetTransform.hpp\"\n\n#include <bit>\n\nnamespace\
    \ zawa {\n\ntemplate <class T>\nvoid InclusionExclusionTransform(usize n,std::vector<T>&\
    \ a) {\n    if (a.size())\n        a[0]=0;\n    for (usize i = 1 ; i < a.size()\
    \ ; i++)\n        if (std::popcount(i)%2==0)\n            a[i]*=-1;\n    SubsetZetaTransform(n,a);\n\
    }\n\n} // namespace zawa\n"
  dependsOn:
  - Src/Sequence/SubsetTransform.hpp
  - Src/Template/TypeAlias.hpp
  isVerificationFile: false
  path: Src/Sequence/InclusionExclusionTransform.hpp
  requiredBy: []
  timestamp: '2026-12-06 13:57:31+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Test/AtCoder/abc487_g.test.cpp
  - Test/My/Sequence/InclusionExclusionTransform.test.cpp
documentation_of: Src/Sequence/InclusionExclusionTransform.hpp
layout: document
title: "\u5305\u9664\u5909\u63DB"
---

## 概要

```
template <class T>
void InclusionExclusionTransform(usize n, std::vector<T>& a)
```

集合 $S_0,S_1,\dots,S_{n-1}$ に対して、各部分集合 $T$ の `a[T]` に $T$ に属する集合の共通部分の値が格納されているとする。この関数は `a` をインプレースで変換し、各部分集合 $S$ について、その和集合の値を格納する。変換前の値を $A[T]$、変換後の値を $B[S]$ と書くと、

空でない $S$ に対して、変換後の値は包除原理により次のように表される。

$$
B[S]
= \sum_{\emptyset \ne T \subseteq S} (-1)^{|T|+1} A[T]
$$

空集合については、和集合の値を $0$ とするため、変換後の `a[0]` は $0$ になる。入力の `a[0]` は変換結果に使われず、上書きされる。

実装では、空集合以外の要素のうち要素数が偶数の部分集合の値を符号反転し、その後 `SubsetZetaTransform` を適用する。配列の要素数は $2^n$ で、添字は集合を表すビットマスクとする。要素型 `T` は加算と `-1` 倍をサポートする必要がある。

## 計算量

時間計算量は $O(n2^n)$、追加の空間計算量は $O(1)$ である。

## メモ

$A[0]=0$ を満たす配列 $A$ に対して、この変換は自身が逆変換となっている。したがって、和集合の値が格納された配列に適用すると、空集合以外の部分集合について積集合の値が得られる。特に、変換を二回適用すると元の配列に戻る。

# 更新履歴

- 2026/12/06: 新規追加
