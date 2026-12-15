---
title: DSU のマージ過程の木
documentation_of: //Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp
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
