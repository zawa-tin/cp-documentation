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
    - https://atcoder.jp/contests/nikkei2019-qual/submissions/81503872
    - https://atcoder.jp/contests/nikkei2019-qual/tasks/nikkei2019_qual_e
    - https://judge.yosupo.jp/problem/aplusb
  bundledCode: "#line 1 \"Test/AtCoder/nikkei2019_qual_e.test.cpp\"\n// #define PROBLEM\
    \ \"https://atcoder.jp/contests/nikkei2019-qual/tasks/nikkei2019_qual_e\"\n#define\
    \ PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n/*\n * \u5168\u56FD\u7D71\
    \u4E00\u30D7\u30ED\u30B0\u30E9\u30DF\u30F3\u30B0\u738B\u6C7A\u5B9A\u6226\u4E88\
    \u9078 E - Weights on Vertices and Edges\n * https://atcoder.jp/contests/nikkei2019-qual/submissions/81503872\n\
    \ */\n#line 2 \"Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp\"\n\n#line\
    \ 2 \"Src/Template/TypeAlias.hpp\"\n\n#include <cstdint>\n#include <cstddef>\n\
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
    };\n\n} // namespace zawa\n#line 9 \"Test/AtCoder/nikkei2019_qual_e.test.cpp\"\
    \n#include <iostream>\n#include <tuple>\n#line 12 \"Test/AtCoder/nikkei2019_qual_e.test.cpp\"\
    \nusing namespace std;\nint main() {\n#ifdef ATCODER\n    cin.tie(0);\n    cout.tie(0);\n\
    \    ios::sync_with_stdio(0);\n    int N,M;\n    cin >> N >> M;\n    vector<int>\
    \ X(N);\n    for (auto& x : X)\n        cin >> x;\n    vector<tuple<int,int,int>>\
    \ E(M);\n    for (auto& [y,a,b] : E) {\n        cin >> a >> b >> y;\n        a--;\
    \ b--;\n    }\n    ranges::sort(E);\n    vector<int> EY(N);\n    vector<long long>\
    \ SUMX(N);\n    for (int i = 0 ; i < N ; i++)\n        SUMX[i]=X[i];\n    zawa::DSUMergeTree\
    \ T(N);\n    for (auto [y,a,b] : E) {\n        T.merge(a,b,[&](int nd,int u,int\
    \ v)->void{\n                    while (nd>=ssize(EY)) {\n                   \
    \     EY.push_back(0);\n                        SUMX.push_back(0);\n         \
    \           }\n                    EY[nd]=y;\n                    if (u==v)\n\
    \                        SUMX[nd]=SUMX[u];\n                    else\n       \
    \                 SUMX[nd]=SUMX[u]+SUMX[v];\n                });\n    }\n    vector<int>\
    \ dp(T.treeSize());\n    T.bottomUp([&](int v)->void{\n                if (v<N\
    \ or SUMX[v]>=EY[v])\n                    return;\n                if (T.right(v)==-1)\n\
    \                    dp[v]=dp[T.left(v)]+1; \n                else\n         \
    \           dp[v]=dp[T.left(v)]+dp[T.right(v)]+1;\n            });\n    cout <<\
    \ dp[T.treeSize()-1] << '\\n';\n#else\n    int a,b;\n    cin >> a >> b;\n    cout\
    \ << a+b << '\\n';\n#endif\n}\n"
  code: "// #define PROBLEM \"https://atcoder.jp/contests/nikkei2019-qual/tasks/nikkei2019_qual_e\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/aplusb\"\n/*\n * \u5168\u56FD\
    \u7D71\u4E00\u30D7\u30ED\u30B0\u30E9\u30DF\u30F3\u30B0\u738B\u6C7A\u5B9A\u6226\
    \u4E88\u9078 E - Weights on Vertices and Edges\n * https://atcoder.jp/contests/nikkei2019-qual/submissions/81503872\n\
    \ */\n#include \"../../Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp\"\n\
    #include <algorithm>\n#include <iostream>\n#include <tuple>\n#include <vector>\n\
    using namespace std;\nint main() {\n#ifdef ATCODER\n    cin.tie(0);\n    cout.tie(0);\n\
    \    ios::sync_with_stdio(0);\n    int N,M;\n    cin >> N >> M;\n    vector<int>\
    \ X(N);\n    for (auto& x : X)\n        cin >> x;\n    vector<tuple<int,int,int>>\
    \ E(M);\n    for (auto& [y,a,b] : E) {\n        cin >> a >> b >> y;\n        a--;\
    \ b--;\n    }\n    ranges::sort(E);\n    vector<int> EY(N);\n    vector<long long>\
    \ SUMX(N);\n    for (int i = 0 ; i < N ; i++)\n        SUMX[i]=X[i];\n    zawa::DSUMergeTree\
    \ T(N);\n    for (auto [y,a,b] : E) {\n        T.merge(a,b,[&](int nd,int u,int\
    \ v)->void{\n                    while (nd>=ssize(EY)) {\n                   \
    \     EY.push_back(0);\n                        SUMX.push_back(0);\n         \
    \           }\n                    EY[nd]=y;\n                    if (u==v)\n\
    \                        SUMX[nd]=SUMX[u];\n                    else\n       \
    \                 SUMX[nd]=SUMX[u]+SUMX[v];\n                });\n    }\n    vector<int>\
    \ dp(T.treeSize());\n    T.bottomUp([&](int v)->void{\n                if (v<N\
    \ or SUMX[v]>=EY[v])\n                    return;\n                if (T.right(v)==-1)\n\
    \                    dp[v]=dp[T.left(v)]+1; \n                else\n         \
    \           dp[v]=dp[T.left(v)]+dp[T.right(v)]+1;\n            });\n    cout <<\
    \ dp[T.treeSize()-1] << '\\n';\n#else\n    int a,b;\n    cin >> a >> b;\n    cout\
    \ << a+b << '\\n';\n#endif\n}\n"
  dependsOn:
  - Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp
  - Src/Template/TypeAlias.hpp
  - Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
  isVerificationFile: true
  path: Test/AtCoder/nikkei2019_qual_e.test.cpp
  requiredBy: []
  timestamp: '2026-12-15 19:49:43+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: Test/AtCoder/nikkei2019_qual_e.test.cpp
layout: document
redirect_from:
- /verify/Test/AtCoder/nikkei2019_qual_e.test.cpp
- /verify/Test/AtCoder/nikkei2019_qual_e.test.cpp.html
title: Test/AtCoder/nikkei2019_qual_e.test.cpp
---
