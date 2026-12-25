---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
    title: Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
  - icon: ':heavy_check_mark:'
    path: Src/Template/TypeAlias.hpp
    title: "\u6A19\u6E96\u30C7\u30FC\u30BF\u578B\u306E\u30A8\u30A4\u30EA\u30A2\u30B9"
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/abc314_f.test.cpp
    title: Test/AtCoder/abc314_f.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/nikkei2019_qual_e.test.cpp
    title: Test/AtCoder/nikkei2019_qual_e.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/vnoi/icpc26_re_m.test.cpp
    title: Test/vnoi/icpc26_re_m.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp\"\n\n\
    #line 2 \"Src/Template/TypeAlias.hpp\"\n\n#include <cstdint>\n#include <cstddef>\n\
    \nnamespace zawa {\n\nusing i16 = std::int16_t;\nusing i32 = std::int32_t;\nusing\
    \ i64 = std::int64_t;\nusing i128 = __int128_t;\n\nusing u8 = std::uint8_t;\n\
    using u16 = std::uint16_t;\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    \nusing usize = std::size_t;\n\n} // namespace zawa\n#line 2 \"Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp\"\
    \n\n#line 4 \"Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <numeric>\n#include <vector>\n#include\
    \ <concepts>\n#include <optional>\n\nnamespace zawa {\n\nclass DisjointSetUnion\
    \ {\npublic:\n\n    DisjointSetUnion() = default;\n\n    DisjointSetUnion(usize\
    \ n) : n_{n}, comps_{n}, data_(n, -1) {\n        data_.shrink_to_fit();\n    }\n\
    \    \n    u32 leader(u32 v) {\n        return data_[v] < 0 ? v : static_cast<u32>(data_[v]\
    \ = leader(data_[v]));\n    }\n\n    bool same(u32 u, u32 v) {\n        return\
    \ leader(u) == leader(v);\n    }\n\n    bool merge(u32 u, u32 v) {\n        assert(u\
    \ < n_);\n        assert(v < n_);\n        u = leader(u);\n        v = leader(v);\n\
    \        if (u == v) return false;\n        comps_--;\n        if (data_[u] >\
    \ data_[v]) std::swap(u, v);\n        data_[u] += data_[v];\n        data_[v]\
    \ = u;\n        return true;\n    }\n\n    std::optional<u32> mergeAndLeader(u32\
    \ u,u32 v) {\n        assert(u < n_);\n        assert(v < n_);\n        u = leader(u);\n\
    \        v = leader(v);\n        if (u == v) \n            return std::nullopt;\n\
    \        comps_--;\n        if (data_[u] > data_[v]) std::swap(u, v);\n      \
    \  data_[u] += data_[v];\n        data_[v] = u;\n        return u;\n    }\n\n\
    \    inline usize size() const noexcept {\n        return n_;\n    }\n\n    usize\
    \ size(u32 v) {\n        assert(v < n_);\n        return static_cast<usize>(-data_[leader(v)]);\n\
    \    }\n\n    inline usize components() const noexcept {\n        return comps_;\n\
    \    }\n\n    template <class T = usize>\n    std::vector<std::vector<T>> enumerate()\
    \ requires std::convertible_to<usize, T> {\n        std::vector<std::vector<T>>\
    \ res(n_);\n        for (usize v{} ; v < n_ ; v++) {\n            res[leader(v)].push_back(static_cast<T>(v));\n\
    \        }\n        std::erase_if(res, [](const auto& arr) -> bool { return arr.empty();\
    \ });\n        return res;\n    }\n\nprivate:\n    usize n_{}, comps_{};\n   \
    \ std::vector<i32> data_;\n};\n\n} // namespace zawa\n#line 5 \"Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp\"\
    \n\n#line 9 \"Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp\"\n\nnamespace\
    \ zawa {\n\nclass DSUMergeTree {\nprivate:\n\n    struct Node {\n        i32 left=-1,right=-1,par=-1;\n\
    \    };\n\npublic:\n\n    DSUMergeTree()=default;\n\n    explicit DSUMergeTree(usize\
    \ N) : m_n{N},m_dsu(N),m_pos(N),m_nodes(N) {\n        std::iota(m_pos.begin(),m_pos.end(),0);\n\
    \    }\n\n    inline usize size() const noexcept {\n        return m_n;\n    }\n\
    \n    inline usize treeSize() const noexcept {\n        return m_nodes.size();\n\
    \    }\n\n    template <class F>\n    void merge(u32 u,u32 v,F f) {\n        assert(u\
    \ < size());\n        assert(v < size());\n        auto x=m_pos[m_dsu.leader(u)],y=m_pos[m_dsu.leader(v)];\n\
    \        const usize nd=m_nodes.size();\n        f(nd,x,y);\n        if (x ==\
    \ y) {\n            m_nodes[x].par=nd;\n            m_nodes.push_back({(i32)x,-1,-1});\n\
    \        }\n        else {\n            m_dsu.merge(u,v);\n            m_nodes[x].par=m_nodes[y].par=nd;\n\
    \            m_nodes.push_back({(i32)x,(i32)y,-1});\n        }\n        m_pos[m_dsu.leader(u)]=nd;\n\
    \    }\n\n    void merge(u32 u,u32 v) {\n        assert(u < size());\n       \
    \ assert(v < size());\n        merge(u,v,[](u32,u32,u32){});\n    }\n\n    bool\
    \ same(u32 u,u32 v) {\n        assert(u < size());\n        assert(v < size());\n\
    \        return m_dsu.same(u,v);\n    }\n\n    u32 root(u32 v) {\n        assert(v\
    \ < size());\n        return m_pos[m_dsu.leader(v)]; \n    }\n\n    inline usize\
    \ components() const noexcept {\n        return m_dsu.components();\n    }\n\n\
    \    inline i32 left(u32 v) const noexcept {\n        assert(v<treeSize());\n\
    \        return m_nodes[v].left;\n    }\n\n    inline i32 right(u32 v) const noexcept\
    \ {\n        assert(v<treeSize());\n        return m_nodes[v].right;\n    }\n\n\
    \    inline i32 par(u32 v) const noexcept {\n        assert(v<treeSize());\n \
    \       return m_nodes[v].par;\n    }\n\n    u32 time(u32 v) const {\n       \
    \ assert(v<treeSize());\n        return v<size()?0:v-size()+1;\n    }\n\n    template\
    \ <class F>\n    void topDown(F f) const {\n        for (usize i = treeSize()\
    \ ; i-- ; ) \n            f(i);\n    }\n\n    template <class F>\n    void bottomUp(F\
    \ f) const {\n        for (usize i = 0 ; i < treeSize() ; i++)\n            f(i);\n\
    \    }\n\n    template <std::integral T>\n    std::vector<T> roots() const {\n\
    \        std::vector<T> res;\n        for (usize i = 0 ; i < treeSize() ; i++)\n\
    \            if (m_nodes[i].par==-1)\n                res.push_back(static_cast<T>(i));\n\
    \        return res;\n    }\n\n    template <std::integral T>\n    std::vector<std::vector<T>>\
    \ graph() const {\n        std::vector<std::vector<T>> res(treeSize());\n    \
    \    auto addEdge=[&](T u,T v) {\n            res[u].push_back(v);\n         \
    \   res[v].push_back(u);\n        };\n        for (usize i = 0 ; i < treeSize()\
    \ ; i++) \n                if (m_nodes[i].par!=-1)\n                    addEdge(static_cast<T>(m_nodes[i].par),static_cast<T>(i));\n\
    \        return res;\n    }\n\nprivate:\n\n    usize m_n{};\n\n    DisjointSetUnion\
    \ m_dsu;\n    \n    std::vector<u32> m_pos;\n\n    std::vector<Node> m_nodes;\n\
    };\n\n} // namespace zawa\n"
  code: "#pragma once\n\n#include \"../../Template/TypeAlias.hpp\"\n#include \"./DisjointSetUnion.hpp\"\
    \n\n#include <cassert>\n#include <numeric>\n#include <vector>\n\nnamespace zawa\
    \ {\n\nclass DSUMergeTree {\nprivate:\n\n    struct Node {\n        i32 left=-1,right=-1,par=-1;\n\
    \    };\n\npublic:\n\n    DSUMergeTree()=default;\n\n    explicit DSUMergeTree(usize\
    \ N) : m_n{N},m_dsu(N),m_pos(N),m_nodes(N) {\n        std::iota(m_pos.begin(),m_pos.end(),0);\n\
    \    }\n\n    inline usize size() const noexcept {\n        return m_n;\n    }\n\
    \n    inline usize treeSize() const noexcept {\n        return m_nodes.size();\n\
    \    }\n\n    template <class F>\n    void merge(u32 u,u32 v,F f) {\n        assert(u\
    \ < size());\n        assert(v < size());\n        auto x=m_pos[m_dsu.leader(u)],y=m_pos[m_dsu.leader(v)];\n\
    \        const usize nd=m_nodes.size();\n        f(nd,x,y);\n        if (x ==\
    \ y) {\n            m_nodes[x].par=nd;\n            m_nodes.push_back({(i32)x,-1,-1});\n\
    \        }\n        else {\n            m_dsu.merge(u,v);\n            m_nodes[x].par=m_nodes[y].par=nd;\n\
    \            m_nodes.push_back({(i32)x,(i32)y,-1});\n        }\n        m_pos[m_dsu.leader(u)]=nd;\n\
    \    }\n\n    void merge(u32 u,u32 v) {\n        assert(u < size());\n       \
    \ assert(v < size());\n        merge(u,v,[](u32,u32,u32){});\n    }\n\n    bool\
    \ same(u32 u,u32 v) {\n        assert(u < size());\n        assert(v < size());\n\
    \        return m_dsu.same(u,v);\n    }\n\n    u32 root(u32 v) {\n        assert(v\
    \ < size());\n        return m_pos[m_dsu.leader(v)]; \n    }\n\n    inline usize\
    \ components() const noexcept {\n        return m_dsu.components();\n    }\n\n\
    \    inline i32 left(u32 v) const noexcept {\n        assert(v<treeSize());\n\
    \        return m_nodes[v].left;\n    }\n\n    inline i32 right(u32 v) const noexcept\
    \ {\n        assert(v<treeSize());\n        return m_nodes[v].right;\n    }\n\n\
    \    inline i32 par(u32 v) const noexcept {\n        assert(v<treeSize());\n \
    \       return m_nodes[v].par;\n    }\n\n    u32 time(u32 v) const {\n       \
    \ assert(v<treeSize());\n        return v<size()?0:v-size()+1;\n    }\n\n    template\
    \ <class F>\n    void topDown(F f) const {\n        for (usize i = treeSize()\
    \ ; i-- ; ) \n            f(i);\n    }\n\n    template <class F>\n    void bottomUp(F\
    \ f) const {\n        for (usize i = 0 ; i < treeSize() ; i++)\n            f(i);\n\
    \    }\n\n    template <std::integral T>\n    std::vector<T> roots() const {\n\
    \        std::vector<T> res;\n        for (usize i = 0 ; i < treeSize() ; i++)\n\
    \            if (m_nodes[i].par==-1)\n                res.push_back(static_cast<T>(i));\n\
    \        return res;\n    }\n\n    template <std::integral T>\n    std::vector<std::vector<T>>\
    \ graph() const {\n        std::vector<std::vector<T>> res(treeSize());\n    \
    \    auto addEdge=[&](T u,T v) {\n            res[u].push_back(v);\n         \
    \   res[v].push_back(u);\n        };\n        for (usize i = 0 ; i < treeSize()\
    \ ; i++) \n                if (m_nodes[i].par!=-1)\n                    addEdge(static_cast<T>(m_nodes[i].par),static_cast<T>(i));\n\
    \        return res;\n    }\n\nprivate:\n\n    usize m_n{};\n\n    DisjointSetUnion\
    \ m_dsu;\n    \n    std::vector<u32> m_pos;\n\n    std::vector<Node> m_nodes;\n\
    };\n\n} // namespace zawa\n"
  dependsOn:
  - Src/Template/TypeAlias.hpp
  - Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
  isVerificationFile: false
  path: Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp
  requiredBy: []
  timestamp: '2026-12-15 19:49:43+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Test/AtCoder/abc314_f.test.cpp
  - Test/AtCoder/nikkei2019_qual_e.test.cpp
  - Test/vnoi/icpc26_re_m.test.cpp
documentation_of: Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp
layout: document
title: "DSU \u306E\u30DE\u30FC\u30B8\u904E\u7A0B\u306E\u6728"
---

## 概要

Disjoint Set Union のマージ過程を根付き二分木の森として管理する。初めは $N$ 個の要素がそれぞれ単独で木をなす。各要素を葉とし、`merge` を呼ぶたびに、その操作に対応する頂点を一つ追加する。

新しい頂点を根とする部分木の葉は、マージ直後の連結成分の要素とちょうど一致する。以後のマージでこの頂点に親ができても、その部分木は変化しない。この性質を利用して、過去の連結成分に対する集計を木 DP で行える。

**既に同じ連結成分に属する二要素をマージした場合も頂点を追加する。** 例えば辺を一本ずつ追加する問題では、連結成分が変化しない辺も含めて、各辺に一つずつ内部頂点を対応させられる。

### 例

```cpp
zawa::DSUMergeTree t(4);
t.merge(0, 1);
t.merge(2, 1);
t.merge(0, 2);
```

| 操作 | 新しい根 | 左の子 | 右の子 | 部分木に含まれる葉 |
|---|---|---|---|---|
| `merge(0, 1)` | 4 | 0 | 1 | 0, 1 |
| `merge(2, 1)` | 5 | 2 | 4 | 0, 1, 2 |
| `merge(0, 2)` | 6 | 5 | なし | 0, 1, 2 |

三回目の操作で頂点 $5$ に親 $6$ ができる。連結成分数は変わらず、`t.roots<int>()` は $3, 6$ をこの順に返す。

## 使い方

以下、これまでに `merge` を呼んだ回数を $M$ とする。元の要素の番号は $[0,N)$、森の頂点番号は $[0,N+M)$ である。頂点番号は `i32` で表せる範囲で使用すること。

### コンストラクタ・サイズ

```cpp
DSUMergeTree();
explicit DSUMergeTree(usize N);
usize size() const;
usize treeSize() const;
usize components() const;
```

引数を省略した場合は空の森を作る。`size()` は初期要素数 $N$、`treeSize()` は頂点数 $N+M$、`components()` は現在の連結成分数を返す。

構築に $O(N)$ 時間、各取得に $O(1)$ 時間を要する。全体の空間計算量は $O(N+M)$ である。

### 連結判定・根の取得

```cpp
bool same(u32 u, u32 v);
u32 root(u32 v);
```

引数には元の要素番号を指定する。`same(u, v)` は二要素が現在同じ連結成分に属するかを返す。`root(v)` は $v$ を含む木の現在の根の頂点番号を返す。返り値は $N$ 以上になることがある。

いずれも償却 $O(\alpha(N))$ 時間。

### マージ

```cpp
void merge(u32 u, u32 v);
template <class F>
void merge(u32 u, u32 v, F f);
```

元の要素 $u,v$ が属する連結成分を併合する。操作直前の `root(u)` を $x$、`root(v)` を $y$ とし、新しい頂点 $p$ を根とする。

- $x \ne y$ のとき、左の子を $x$、右の子を $y$ とする。左右の順序は引数の順序に従う。
- $x=y$ のとき、左の子を $x$ とし、右の子は持たない。

関数を渡した場合、**DSU と森を更新する前に** `f(p, x, y)` を一度呼ぶ。この時点で $p$ は `treeSize()` に等しく、まだ `left(p)` などで参照できない。同じ成分をマージするときも $x,y$ には同じ根の番号が渡される。

例えば、各頂点が表す連結成分の要素数を次のように記録できる。

```cpp
zawa::DSUMergeTree t(N);
std::vector<int> cnt(N, 1);
for (auto [u, v] : edges) {
    t.merge(u, v, [&](int p, int x, int y) {
        // p == cnt.size()
        cnt.push_back(x == y ? cnt[x] : cnt[x] + cnt[y]);
    });
}
```

二つの異なる成分を併合した操作だけを記録したい場合は、`if (!t.same(u, v)) t.merge(u, v);` とすればよい。この場合、時刻は実際に `merge` を呼んだ回数で数える。

関数のコピーと実行を除き、償却 $O(\alpha(N))$ 時間。

### 頂点の情報

```cpp
i32 left(u32 v) const;
i32 right(u32 v) const;
i32 par(u32 v) const;
u32 time(u32 v) const;
```

森の頂点 $v$ について、`left`、`right`、`par` はそれぞれ左の子、右の子、親の頂点番号を返す。該当する頂点が存在しない場合は $-1$ を返す。

`time(v)` は葉なら $0$、内部頂点なら $v-N+1$ を返す。すなわち $i$ 回目の操作で追加される頂点は $N+i-1$ である。いずれも $O(1)$ 時間。

### 木 DP

```cpp
template <class F>
void bottomUp(F f) const;
template <class F>
void topDown(F f) const;
```

葉を含む全頂点について一度ずつ `f(v)` を呼ぶ。親の頂点番号は必ず子より大きいため、頂点番号の昇順に走査する `bottomUp` では子が親に先行し、降順に走査する `topDown` では親が子に先行する。

例えば、各操作で対象の連結成分に含まれる全要素に $1$ を加えるとき、各要素の最終的な値を次のように求められる。

```cpp
std::vector<int> ans(t.treeSize(), 0);
t.topDown([&](int v) {
    if (t.left(v) == -1) return;
    ++ans[v];
    ans[t.left(v)] += ans[v];
    if (t.right(v) != -1) ans[t.right(v)] += ans[v];
});
// ans[0], ..., ans[N - 1] が各要素の答え
```

いずれも関数のコピーと実行を除き $O(N+M)$ 時間。

### 根の列挙・隣接リストの構築

```cpp
template <std::integral T>
std::vector<T> roots() const;
template <std::integral T>
std::vector<std::vector<T>> graph() const;
```

`roots<int>()` は孤立した葉も含めて根の頂点番号を昇順に列挙する。`graph<int>()` は森の無向隣接リストを返す。どちらも頂点番号を表せる整数型を明示して呼び出す。いずれも $O(N+M)$ 時間。

例えば、最終的に連結なら `t.graph<int>()` を `t.root(0)` で根付けて LCA を求めることで、二要素が初めて同じ連結成分に属した時刻を取得できる。二要素をともに含む最初の成分が、それらの葉の最小共通祖先に対応するためである。

```cpp
zawa::HeavyLightDecomposition<int> hld(t.graph<int>(), t.root(0));
auto first = t.time(hld.lca(u, v));
```

マージ過程の木の高さは $M$ に達し得る。再帰 DFS を用いるライブラリと組み合わせる際はスタックの使用量に注意すること。

## 問題例

- [ABC314 F - A Certain Game](https://atcoder.jp/contests/abc314/tasks/abc314_f) 各チームの人数を集計し、勝利回数の期待値を根から葉へ伝播する。
- [全国統一プログラミング王決定戦予選 E - Weights on Vertices and Edges](https://atcoder.jp/contests/nikkei2019-qual/tasks/nikkei2019_qual_e) 同じ成分内の辺も含めて各辺に内部頂点を対応させ、成分の頂点重みの総和を記録する。
- [ICPC 2026 Asia Danang Regional M - Maximum Minimum Maximum Minimum](https://oj.vnoi.info/problem/icpc26_re_m) 最小全域木の辺を重みの昇順に追加すると、二頂点の最小共通祖先に対応する辺の重みが、二頂点間のパス上の最大辺重みの最小値となる。

# 更新履歴

- 2026/12/15: 新規追加(ドキュメントはAI生成)
