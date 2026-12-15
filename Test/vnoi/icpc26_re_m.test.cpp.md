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
    path: Src/Graph/Tree/HeavyLightDecomposition.hpp
    title: Heavy Light Decomposition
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
    - https://oj.vnoi.info/problem/icpc26_re_m
    - https://oj.vnoi.info/submission/14197218
  bundledCode: "#line 1 \"Test/vnoi/icpc26_re_m.test.cpp\"\n// #define PROBLEM \"\
    https://oj.vnoi.info/problem/icpc26_re_m\"\n#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\
    \n/*\n * The 2026 ICPC Asia Danang Regional Contest\n * https://oj.vnoi.info/submission/14197218\n\
    \ */\n#line 2 \"Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp\"\n\n\
    #line 2 \"Src/Template/TypeAlias.hpp\"\n\n#include <cstdint>\n#include <cstddef>\n\
    \nnamespace zawa {\n\nusing i16 = std::int16_t;\nusing i32 = std::int32_t;\nusing\
    \ i64 = std::int64_t;\nusing i128 = __int128_t;\n\nusing u8 = std::uint8_t;\n\
    using u16 = std::uint16_t;\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    \nusing usize = std::size_t;\n\n} // namespace zawa\n#line 4 \"Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <numeric>\n#include <vector>\n\
    #include <concepts>\n#include <optional>\n\nnamespace zawa {\n\nclass DisjointSetUnion\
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
    \ std::vector<i32> data_;\n};\n\n} // namespace zawa\n#line 2 \"Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp\"\
    \n\n#line 5 \"Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp\"\n\n#line 9\
    \ \"Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp\"\n\nnamespace zawa {\n\
    \nclass DSUMergeTree {\nprivate:\n\n    struct Node {\n        i32 left=-1,right=-1,par=-1;\n\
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
    };\n\n} // namespace zawa\n#line 2 \"Src/Graph/Tree/HeavyLightDecomposition.hpp\"\
    \n\n#line 4 \"Src/Graph/Tree/HeavyLightDecomposition.hpp\"\n\n#line 8 \"Src/Graph/Tree/HeavyLightDecomposition.hpp\"\
    \n#include <cmath>\n#include <limits>\n#line 11 \"Src/Graph/Tree/HeavyLightDecomposition.hpp\"\
    \n#include <utility>\n#line 13 \"Src/Graph/Tree/HeavyLightDecomposition.hpp\"\n\
    \nnamespace zawa {\n\ntemplate <std::integral V>\nclass HeavyLightDecomposition\
    \ {\npublic:\n\n    HeavyLightDecomposition() = default;\n\n    HeavyLightDecomposition(std::vector<std::vector<V>>\
    \ T, V root = 0u) \n        : m_n{T.size()}, m_par(m_n), m_top(m_n), m_idx(m_n),\
    \ m_out(m_n),\n        m_inv(m_n), m_bottom(m_n),  m_size(m_n, usize{1}), m_dep(m_n)\
    \ {\n\n            auto dfs1 = [&](auto dfs, V v, V p, usize d) -> usize {\n \
    \               m_par[v] = p;\n                m_dep[v] = d;\n               \
    \ if (p != INVALID) {\n                    for (usize i = 0 ; i + 1 < T[v].size()\
    \ ; i++) \n                        if (T[v][i] == p) {\n                     \
    \       std::swap(T[v][i], T[v].back());\n                            break;\n\
    \                        }\n                    assert(T[v].back() == p);\n  \
    \                  T[v].pop_back();\n                }\n                for (V\
    \ x : T[v])\n                    m_size[v] += dfs(dfs, x, v, d + 1);\n       \
    \         for (usize i = 1 ; i < T[v].size() ; i++) \n                    if (m_size[T[v][0]]\
    \ < m_size[T[v][i]])\n                        std::swap(T[v][0], T[v][i]);\n \
    \               return m_size[v];\n            };\n\n            auto dfs2 = [&](auto\
    \ dfs, V v, V idx, V top) -> V {\n                m_idx[v] = idx++;\n        \
    \        m_inv[m_idx[v]] = v;\n                m_top[v] = top;\n             \
    \   if (T[v].size()) {\n                    idx = dfs(dfs, T[v][0], idx, top);\n\
    \                    for (usize i = 1 ; i < T[v].size() ; i++)\n             \
    \           idx = dfs(dfs, T[v][i], idx, T[v][i]);\n                }\n      \
    \          return m_out[v] = idx;\n            };\n\n            dfs1(dfs1, root,\
    \ INVALID, 0u);\n            dfs2(dfs2, root, 0u, root);\n\n            for (usize\
    \ i = 0 ; i < m_n ; i++)\n                if (m_dep[m_bottom[m_top[i]]] < m_dep[i])\n\
    \                    m_bottom[m_top[i]] = i;\n        }\n\n    inline usize size()\
    \ const noexcept {\n        return m_n;\n    }\n\n    usize size(V v) const noexcept\
    \ {\n        assert(v < (V)size());\n        return m_size[v];\n    }\n\n    usize\
    \ depth(V v) const noexcept {\n        assert(v < (V)size());\n        return\
    \ m_dep[v];\n    }\n\n    V parent(V v) const noexcept {\n        assert(v < (V)size());\n\
    \        return m_par[v];\n    }\n\n    V index(V v) const noexcept {\n      \
    \  assert(v < (V)size());\n        return m_idx[v];\n    }\n\n    V operator[](V\
    \ v) const noexcept {\n        assert(v < (V)size());\n        return m_idx[v];\n\
    \    }\n\n    V top(V v) const noexcept {\n        assert(v < (V)size());\n  \
    \      return m_top[v];\n    }\n\n    V bottom(V v) const noexcept {\n       \
    \ assert(v < (V)size());\n        return m_bottom[m_top[v]];\n    }\n\n    std::pair<V,\
    \ V> heavyPath(V v) const {\n        assert(v < (V)size());\n        return {top(v),\
    \ bottom(v)};\n    }\n\n    std::vector<std::pair<V, V>> decomp(V s, V t) const\
    \ {\n        assert(s < (V)size());\n        assert(t < (V)size());\n        std::vector<std::pair<V,\
    \ V>> res, ser;\n        while (m_top[s] != m_top[t]) {\n            if (m_dep[m_top[s]]\
    \ >= m_dep[m_top[t]]) {\n                res.emplace_back(s, m_top[s]);\n    \
    \            s = m_top[s];\n                if (m_par[s] != INVALID) s = m_par[s];\n\
    \            }\n            else {\n                ser.emplace_back(m_top[t],\
    \ t);\n                t = m_top[t];\n                if (m_par[t] != INVALID)\
    \ t = m_par[t];\n            }\n        }\n        res.emplace_back(s, t);\n \
    \       std::reverse(ser.begin(), ser.end());\n        res.insert(res.end(), ser.begin(),\
    \ ser.end()); \n        return res;\n    }\n\n    std::vector<std::pair<V, V>>\
    \ operator()(V s, V t) const {\n        return decomp(s, t);\n    }\n\n    //\
    \ first > second\u306E\u3068\u304D\u306F\u9006\u5411\u304D\u306E\u30D1\u30B9\n\
    \    // \u9006\u5411\u304D\u306B\u306A\u308B\u53EF\u80FD\u6027\u304C\u3042\u308B\
    \u90FD\u5408\u4E0A\u3001\u9589\u533A\u9593\u3067\u8FD4\u3055\u308C\u308B\u3002\
    \n    std::vector<std::pair<V,V>> pathQuery(V s, V t) const {\n        auto res\
    \ = decomp(s,t);\n        for (auto& [u,v] : res) {\n            u = m_idx[u];\n\
    \            v = m_idx[v];\n        }\n        return res;\n    }\n\n    std::pair<V,V>\
    \ subtreeQuery(V v) const {\n        assert(v < (V)size());\n        return {m_idx[v],m_out[v]};\n\
    \    }\n\n    V lca(V u, V v) const {\n        assert(u < (V)size());\n      \
    \  assert(v < (V)size());\n        while (m_top[u] != m_top[v]) {\n          \
    \  if (m_dep[m_top[u]] >= m_dep[m_top[v]]) {\n                u = m_top[u];\n\
    \                if (m_par[u] != INVALID) u = m_par[u];\n            }\n     \
    \       else {\n                v = m_top[v];\n                if (m_par[v] !=\
    \ INVALID) v = m_par[v];\n            }\n        }\n        return (m_dep[u] <=\
    \ m_dep[v] ? u : v);\n    }\n\n    // is p ancestor of v ?\n    bool isAncestor(V\
    \ v, V p) const {\n        assert(v < (V)size());\n        assert(p < (V)size());\n\
    \        return m_idx[p] <= m_idx[v] and m_out[v] <= m_out[p];\n    }\n\n    std::optional<V>\
    \ levelAncestor(V v, usize step) const {\n        assert(v < (V)size());\n   \
    \     if (step > m_dep[v]) return std::nullopt;\n        while (true) {\n    \
    \        usize dist{m_dep[v] - m_dep[m_top[v]]};\n            if (dist >= step)\
    \ break;\n            step -= dist + 1;\n            v = m_par[m_top[v]];\n  \
    \      }\n        step = (m_dep[v] - m_dep[m_top[v]]) - step;\n        return\
    \ m_inv[m_idx[m_top[v]] + step];\n    }\n\n    std::optional<V> jump(V s, V t,\
    \ usize step) const {\n        assert(s < (V)size());\n        assert(t < (V)size());\n\
    \        V uu{INVALID}, vv{INVALID};\n        usize d{};\n        for (auto [u,\
    \ v] : decomp(s, t)) {\n            usize dist{std::max(m_dep[u], m_dep[v]) -\
    \ std::min(m_dep[u], m_dep[v])};\n            if (dist >= step) {\n          \
    \      uu = u;\n                vv = v;\n                d = dist;\n         \
    \       break;\n            }\n            step -= dist + 1;\n        }\n    \
    \    if (uu == INVALID) \n            return std::nullopt;\n        if (m_dep[uu]\
    \ <= m_dep[vv])\n            return m_inv[m_idx[uu] + step];\n        else\n \
    \           return m_inv[m_idx[vv] + (d - step)];\n    }\n\n    usize distance(V\
    \ s, V t) const {\n        assert(s < (V)size());\n        assert(t < (V)size());\n\
    \        usize res{};\n        for (auto [u, v] : decomp(s, t)) {\n          \
    \  if (m_dep[u] > m_dep[v]) std::swap(u, v);\n            res += m_dep[v] - m_dep[u]\
    \ + 1;\n        }\n        return --res;\n    }\n\nprivate:\n\n    static constexpr\
    \ V INVALID{static_cast<V>(-1)};\n\n    usize m_n{};\n\n    std::vector<V> m_par{},\
    \ m_top{}, m_idx{}, m_out{}, m_inv{}, m_bottom{};\n\n    std::vector<usize> m_size{},\
    \ m_dep{};\n};\n\n} // namespace zawa\n#line 10 \"Test/vnoi/icpc26_re_m.test.cpp\"\
    \nusing namespace zawa;\n#line 12 \"Test/vnoi/icpc26_re_m.test.cpp\"\n#include\
    \ <iostream>\n#include <tuple>\n#line 15 \"Test/vnoi/icpc26_re_m.test.cpp\"\n\
    #include <ranges>\n#line 17 \"Test/vnoi/icpc26_re_m.test.cpp\"\nusing namespace\
    \ std;\nvector<int> MAXMIN(int N,vector<int> X,vector<pair<int,int>> E) {\n  \
    \  vector<vector<int>> G(N);\n    for (auto [u,v] : E) {\n        G[u].push_back(v);\n\
    \        G[v].push_back(u);\n    }\n    vector<int> inv(N,(int)1e9);\n    for\
    \ (int i = 0 ; i < ssize(X) ; i++)\n        inv[X[i]]=i;\n    vector<int> dep(N),sz(N);\n\
    \    auto dfs=[&](auto dfs,int v,int p,int d)->int{\n        sz[v]=inv[v]<ssize(X);\n\
    \        dep[v]=d;\n        for (int x : G[v])\n            if (x!=p) \n     \
    \           sz[v]+=dfs(dfs,x,v,d+1);\n        return sz[v];\n    };\n    dfs(dfs,0,-1,0);\n\
    \    vector<int> res(ssize(X),-1);\n    for (auto [u,v] : E|views::reverse) {\n\
    \        if (dep[u]>dep[v])\n            swap(u,v);\n        if (sz[v]==0 or sz[v]==ssize(X))\n\
    \            continue;\n        vector<int> sub;\n        auto dfs2=[&](auto dfs2,int\
    \ v,int p)->void{\n            if (inv[v]<N)\n                sub.push_back(inv[v]);\n\
    \            for (int x : G[v])\n                if (x!=p)\n                 \
    \   dfs2(dfs2,x,v);\n        };\n        dfs2(dfs2,v,u);\n        assert(ssize(sub));\n\
    \        ranges::sort(sub);\n        int out=0;\n        for (int i = 0 ; i <\
    \ ssize(sub) ; i++) {\n            if (out==sub[i])\n                out++;\n\
    \            else\n                break;\n        }\n        for (int i = 0 ;\
    \ i < ssize(X) ; i++) {\n            if (ranges::binary_search(sub,i))\n     \
    \           res[i]=out;\n            else\n                res[i]=sub[0];\n  \
    \      }\n        break;\n    }\n    return res;\n}\nvector<int> MINMAX(int N,vector<int>\
    \ X,vector<pair<int,int>> E) {\n    DSUMergeTree T(N);\n    vector<int> inv(N,-1);\n\
    \    for (int i = 0 ; i < ssize(X) ; i++)\n        inv[X[i]]=i;\n    vector<int>\
    \ LEFT(N,-1),RIGHT(N,-1),MAXIDX=inv;\n    for (auto [u,v] : E) {\n        T.merge(u,v,[&](int\
    \ nd,int x,int y){\n                    while (nd>=ssize(LEFT)) {\n          \
    \              LEFT.push_back(-1);\n                        RIGHT.push_back(-1);\n\
    \                        MAXIDX.push_back(-1);\n                    }    \n  \
    \                  LEFT[nd]=MAXIDX[x];\n                    RIGHT[nd]=MAXIDX[y];\n\
    \                    MAXIDX[nd]=max(LEFT[nd],RIGHT[nd]);\n                });\n\
    \    }\n    auto G=T.graph<int>();\n    HeavyLightDecomposition HLD(G,(int)T.treeSize()-1);\n\
    \    vector<int> ord(ssize(X));\n    iota(ord.begin(),ord.end(),0);\n    ranges::sort(ord,[&](int\
    \ i,int j)->bool{\n                return HLD[X[i]]<HLD[X[j]]; \n            });\n\
    \    vector<pair<int,int>> res(ssize(X),{-1,(int)1e9});\n    auto chopt=[&](pair<int,int>&\
    \ p,pair<int,int> q) {\n        if (p.first<q.first)\n            p=q;\n     \
    \   else if (p.first==q.first and p.second<q.second)\n            p=q;\n    };\n\
    \    for (int i = 0 ; i < ssize(X) ; i++) {\n        if (i+1<ssize(X)) {\n   \
    \         int la=HLD.lca(X[ord[i]],X[ord[i+1]]);\n            int idx=LEFT[la]^RIGHT[la]^ord[i];\n\
    \            int d=HLD.depth(la);\n            chopt(res[ord[i]],pair{d,idx});\n\
    \        }\n        if (i) {\n            int la=HLD.lca(X[ord[i]],X[ord[i-1]]);\n\
    \            int idx=LEFT[la]^RIGHT[la]^ord[i];\n            int d=HLD.depth(la);\n\
    \            chopt(res[ord[i]],pair{d,idx});\n        }\n    }\n    vector<int>\
    \ out(ssize(X));\n    for (int i = 0 ; i < ssize(X) ; i++)\n        out[i]=res[i].second;\n\
    \    return out;\n}\nvoid solve(int N,vector<int> X,vector<pair<int,int>> E) {\n\
    \    auto print=[&](const vector<int>& a)->void {\n        for (int i = 0 ; i\
    \ < ssize(a) ; i++)\n            cout << a[i]+1 << (i+1==ssize(a)?'\\n':' ');\n\
    \    };\n    print(MAXMIN(N,X,E));\n    print(MINMAX(N,X,E));\n}\nint main() {\n\
    #ifdef ATCODER\n    cin.tie(0);\n    cout.tie(0);\n    ios::sync_with_stdio(0);\n\
    \    int T;\n    cin >> T;\n    while (T--) {\n        int N,M,P;\n        cin\
    \ >> N >> M >> P;\n        vector<int> X(P);\n        for (int& x : X) {\n   \
    \         cin >> x;\n            x--;\n        }\n        vector<tuple<int,int,int>>\
    \ E(M);\n        for (auto& [w,u,v] : E) {\n            cin >> u >> v >> w;\n\
    \            u--; v--;\n        }\n        ranges::sort(E);\n        DisjointSetUnion\
    \ dsu(N);\n        vector<pair<int,int>> MST;\n        MST.reserve(N-1);\n   \
    \     for (auto [_,u,v] : E) \n            if (dsu.merge(u,v))\n             \
    \   MST.push_back({u,v});\n        solve(N,X,MST);\n    }\n#else\n    int a,b;\n\
    \    cin >> a >> b;\n    cout << a+b << '\\n';\n#endif\n}\n"
  code: "// #define PROBLEM \"https://oj.vnoi.info/problem/icpc26_re_m\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n/*\n * The 2026 ICPC Asia\
    \ Danang Regional Contest\n * https://oj.vnoi.info/submission/14197218\n */\n\
    #include \"../../Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp\"\n#include\
    \ \"../../Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp\"\n#include \"../../Src/Graph/Tree/HeavyLightDecomposition.hpp\"\
    \nusing namespace zawa;\n#include <algorithm>\n#include <iostream>\n#include <tuple>\n\
    #include <vector>\n#include <ranges>\n#include <numeric>\nusing namespace std;\n\
    vector<int> MAXMIN(int N,vector<int> X,vector<pair<int,int>> E) {\n    vector<vector<int>>\
    \ G(N);\n    for (auto [u,v] : E) {\n        G[u].push_back(v);\n        G[v].push_back(u);\n\
    \    }\n    vector<int> inv(N,(int)1e9);\n    for (int i = 0 ; i < ssize(X) ;\
    \ i++)\n        inv[X[i]]=i;\n    vector<int> dep(N),sz(N);\n    auto dfs=[&](auto\
    \ dfs,int v,int p,int d)->int{\n        sz[v]=inv[v]<ssize(X);\n        dep[v]=d;\n\
    \        for (int x : G[v])\n            if (x!=p) \n                sz[v]+=dfs(dfs,x,v,d+1);\n\
    \        return sz[v];\n    };\n    dfs(dfs,0,-1,0);\n    vector<int> res(ssize(X),-1);\n\
    \    for (auto [u,v] : E|views::reverse) {\n        if (dep[u]>dep[v])\n     \
    \       swap(u,v);\n        if (sz[v]==0 or sz[v]==ssize(X))\n            continue;\n\
    \        vector<int> sub;\n        auto dfs2=[&](auto dfs2,int v,int p)->void{\n\
    \            if (inv[v]<N)\n                sub.push_back(inv[v]);\n         \
    \   for (int x : G[v])\n                if (x!=p)\n                    dfs2(dfs2,x,v);\n\
    \        };\n        dfs2(dfs2,v,u);\n        assert(ssize(sub));\n        ranges::sort(sub);\n\
    \        int out=0;\n        for (int i = 0 ; i < ssize(sub) ; i++) {\n      \
    \      if (out==sub[i])\n                out++;\n            else\n          \
    \      break;\n        }\n        for (int i = 0 ; i < ssize(X) ; i++) {\n   \
    \         if (ranges::binary_search(sub,i))\n                res[i]=out;\n   \
    \         else\n                res[i]=sub[0];\n        }\n        break;\n  \
    \  }\n    return res;\n}\nvector<int> MINMAX(int N,vector<int> X,vector<pair<int,int>>\
    \ E) {\n    DSUMergeTree T(N);\n    vector<int> inv(N,-1);\n    for (int i = 0\
    \ ; i < ssize(X) ; i++)\n        inv[X[i]]=i;\n    vector<int> LEFT(N,-1),RIGHT(N,-1),MAXIDX=inv;\n\
    \    for (auto [u,v] : E) {\n        T.merge(u,v,[&](int nd,int x,int y){\n  \
    \                  while (nd>=ssize(LEFT)) {\n                        LEFT.push_back(-1);\n\
    \                        RIGHT.push_back(-1);\n                        MAXIDX.push_back(-1);\n\
    \                    }    \n                    LEFT[nd]=MAXIDX[x];\n        \
    \            RIGHT[nd]=MAXIDX[y];\n                    MAXIDX[nd]=max(LEFT[nd],RIGHT[nd]);\n\
    \                });\n    }\n    auto G=T.graph<int>();\n    HeavyLightDecomposition\
    \ HLD(G,(int)T.treeSize()-1);\n    vector<int> ord(ssize(X));\n    iota(ord.begin(),ord.end(),0);\n\
    \    ranges::sort(ord,[&](int i,int j)->bool{\n                return HLD[X[i]]<HLD[X[j]];\
    \ \n            });\n    vector<pair<int,int>> res(ssize(X),{-1,(int)1e9});\n\
    \    auto chopt=[&](pair<int,int>& p,pair<int,int> q) {\n        if (p.first<q.first)\n\
    \            p=q;\n        else if (p.first==q.first and p.second<q.second)\n\
    \            p=q;\n    };\n    for (int i = 0 ; i < ssize(X) ; i++) {\n      \
    \  if (i+1<ssize(X)) {\n            int la=HLD.lca(X[ord[i]],X[ord[i+1]]);\n \
    \           int idx=LEFT[la]^RIGHT[la]^ord[i];\n            int d=HLD.depth(la);\n\
    \            chopt(res[ord[i]],pair{d,idx});\n        }\n        if (i) {\n  \
    \          int la=HLD.lca(X[ord[i]],X[ord[i-1]]);\n            int idx=LEFT[la]^RIGHT[la]^ord[i];\n\
    \            int d=HLD.depth(la);\n            chopt(res[ord[i]],pair{d,idx});\n\
    \        }\n    }\n    vector<int> out(ssize(X));\n    for (int i = 0 ; i < ssize(X)\
    \ ; i++)\n        out[i]=res[i].second;\n    return out;\n}\nvoid solve(int N,vector<int>\
    \ X,vector<pair<int,int>> E) {\n    auto print=[&](const vector<int>& a)->void\
    \ {\n        for (int i = 0 ; i < ssize(a) ; i++)\n            cout << a[i]+1\
    \ << (i+1==ssize(a)?'\\n':' ');\n    };\n    print(MAXMIN(N,X,E));\n    print(MINMAX(N,X,E));\n\
    }\nint main() {\n#ifdef ATCODER\n    cin.tie(0);\n    cout.tie(0);\n    ios::sync_with_stdio(0);\n\
    \    int T;\n    cin >> T;\n    while (T--) {\n        int N,M,P;\n        cin\
    \ >> N >> M >> P;\n        vector<int> X(P);\n        for (int& x : X) {\n   \
    \         cin >> x;\n            x--;\n        }\n        vector<tuple<int,int,int>>\
    \ E(M);\n        for (auto& [w,u,v] : E) {\n            cin >> u >> v >> w;\n\
    \            u--; v--;\n        }\n        ranges::sort(E);\n        DisjointSetUnion\
    \ dsu(N);\n        vector<pair<int,int>> MST;\n        MST.reserve(N-1);\n   \
    \     for (auto [_,u,v] : E) \n            if (dsu.merge(u,v))\n             \
    \   MST.push_back({u,v});\n        solve(N,X,MST);\n    }\n#else\n    int a,b;\n\
    \    cin >> a >> b;\n    cout << a+b << '\\n';\n#endif\n}\n"
  dependsOn:
  - Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
  - Src/Template/TypeAlias.hpp
  - Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp
  - Src/Graph/Tree/HeavyLightDecomposition.hpp
  isVerificationFile: true
  path: Test/vnoi/icpc26_re_m.test.cpp
  requiredBy: []
  timestamp: '2026-12-15 22:36:37+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Test/vnoi/icpc26_re_m.test.cpp
layout: document
redirect_from:
- /verify/Test/vnoi/icpc26_re_m.test.cpp
- /verify/Test/vnoi/icpc26_re_m.test.cpp.html
title: Test/vnoi/icpc26_re_m.test.cpp
---
