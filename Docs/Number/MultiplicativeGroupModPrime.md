---
title: 素数 $P$ を法とする乗法群 $\mathbb{F}_P^\times$
documentation_of: //Src/Number/MultiplicativeGroupModPrime.hpp
---

## 概要

素数 $P$ に対し、乗法群 $\mathbb{F}_P^\times$ の原始根の探索と、各元の位数の計算を行います。

元 $x$ の **位数** とは、$x^d \equiv 1 \pmod P$ を満たす最小の正整数 $d$ です。位数が $P-1$ である元を **原始根** といいます。原始根 $g$ を一つ取ると、$g^0,g^1,\ldots,g^{P-2}$ を $P$ で割った余りには $1$ から $P-1$ までの整数がちょうど一度ずつ現れます。

## ライブラリの使い方

```cpp
zawa::MultiplicativeGroupModPrime<unsigned> group(7);
auto g = group.primitiveRoot(); // 3 または 5
group.order(g);                // 6
group.order(2);                // 3
group.pow(2, 3);               // 1
```

以下、$k$ を $P-1$ の相異なる素因数の個数とします。剰余乗算は $O(1)$ 時間で行えるとします。

#### コンストラクタ

```cpp
explicit MultiplicativeGroupModPrime(T P)
```

試し割りで $P-1$ を素因数分解し、結果を保持します。素数判定は行いません。

**制約**: $P$ は素数。型 `T` には `unsigned int` や `unsigned long long` などの符号なし整数型を使用してください。乗算の中間結果に `__uint128_t` を使用します。

**時間計算量**: $O(\sqrt P)$

**空間計算量**: $O(k+1)$

<br />

#### P

```cpp
T P() const noexcept
```

コンストラクタに渡した $P$ を返します。

**計算量**: $O(1)$

<br />

#### pow

```cpp
T pow(T a, T exp) const
```

$a^{\mathrm{exp}}$ を $P$ で割った余りを返します。指数が $0$ のときは $a$ によらず $1$ を返します。

**計算量**: $O(\log(\mathrm{exp}+2))$

<br />

#### primitiveRoot

```cpp
T primitiveRoot()
```

$P$ の原始根を一つ返します。最小とは限りません。二回目以降は初回と同じ値を返します。

**計算量**: 初回は候補を独立一様に選ぶと仮定して期待 $O\left(\frac{P-1}{\varphi(P-1)} k\log P\right)$、二回目以降は $O(1)$ です。ここで $\varphi$ はオイラーのトーシェント関数です。$P=2,998244353,1000000007$ の場合は初回も $O(1)$ です。

<br />

#### order

```cpp
T order(T x)
```

$x$ を $P$ で割った余りの位数を返します。事前に `primitiveRoot()` を呼ぶ必要はありません。

**制約**: $x \not\equiv 0 \pmod P$

**計算量**: $P>2$ のとき $O(\log P\log(k+1))$、$P=2$ のとき $O(1)$


#### factorize

```cpp
std::vector<zawa::Factorize<T>> factorize() const
```

$P-1$の素因数分解を返します。この素因数分解はコンストラクタの時点で行われており、単に計算済の`std::vector`を返す処理です。

## アルゴリズム

以下では $P>2$ とし、$P-1=\prod_{i=1}^k p_i^{e_i}$ と素因数分解します。

### 原始根の探索

元 $g$ の位数は $P-1$ の約数です。真の約数であれば、ある $i$ について $(P-1)/p_i$ の約数にもなります。従って、すべての $i$ について

$$
g^{(P-1)/p_i} \not\equiv 1 \pmod P
$$

が成り立つことが $g$ が原始根であるための必要十分条件です。

$1$ 以上 $P-1$ 以下の整数から候補を一様に選び、この条件を満たすまで繰り返します。原始根は $\varphi(P-1)$ 個あるので、独立に選ぶときの試行回数の期待値は $(P-1)/\varphi(P-1)$ です。

### 位数の計算

$x$ の位数を $d=\prod_{i=1}^k p_i^{f_i}$ とおきます。$q_i=p_i^{e_i}$ として $y_i=x^{(P-1)/q_i}$ を考えると、

$$
\operatorname{ord}(y_i)
=\frac{d}{\gcd(d,(P-1)/q_i)}
=p_i^{f_i}
$$

です。従って、$y_i$ が $1$ になるまで $p_i$ 乗を繰り返すと、その回数が $f_i$ になります。この部分に必要な剰余乗算の回数は全体で

$$
O\left(\sum_{i=1}^k f_i\log p_i\right)
=O(\log d)
=O(\log P)
$$

です。

残る問題は $y_1,\ldots,y_k$ をまとめて求めることです。葉に $q_1,\ldots,q_k$ を並べた高さ $O(\log(k+1))$ の二分木を用意し、各頂点 $v$ にその部分木に含まれる葉の積 $Q_v$ を持たせます。この木は初回の `order` の呼び出し時に構築し、以降は使い回します。

根に $x$ を置き、各頂点 $v$ に $x^{(P-1)/Q_v}$ が置かれるように上から順に値を伝えます。左右の子を $l,r$ とすると $Q_v=Q_lQ_r$ なので、左の子には親の値を $Q_r$ 乗したものを、右の子には親の値を $Q_l$ 乗したものを渡せばよいです。これで各葉に $y_i$ が得られます。

同じ深さの頂点は部分木が互いに素なので、その深さで累乗の指数に使う値の積は高々 $P-1$ です。従って一段あたりの剰余乗算は $O(\log P)$ 回で済み、全体の計算量は $O(\log P\log(k+1))$ となります。

## 更新履歴

- 2026/12/26: 実装。Library Checker の Mul Modp Convolution と AtCoder Beginner Contest 335 G で verify。(ドキュメントはAI生成)

