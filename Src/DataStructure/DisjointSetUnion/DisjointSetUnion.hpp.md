---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Src/Template/TypeAlias.hpp
    title: "\u6A19\u6E96\u30C7\u30FC\u30BF\u578B\u306E\u30A8\u30A4\u30EA\u30A2\u30B9"
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp
    title: "DSU \u306E\u30DE\u30FC\u30B8\u904E\u7A0B\u306E\u6728"
  - icon: ':heavy_check_mark:'
    path: Src/DataStructure/DisjointSetUnion/MonoidDSU.hpp
    title: Src/DataStructure/DisjointSetUnion/MonoidDSU.hpp
  - icon: ':heavy_check_mark:'
    path: Src/Graph/Tree/MoonTree.hpp
    title: Src/Graph/Tree/MoonTree.hpp
  - icon: ':heavy_check_mark:'
    path: Src/Graph/Tree/OfflineLowestCommonAncestor.hpp
    title: Src/Graph/Tree/OfflineLowestCommonAncestor.hpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: Test/AOJ/2559.test.cpp
    title: Test/AOJ/2559.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/abc314_f.test.cpp
    title: Test/AtCoder/abc314_f.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/abc451_f.test.cpp
    title: Test/AtCoder/abc451_f.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/abc451_g.test.cpp
    title: Test/AtCoder/abc451_g.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/abc477_g.test.cpp
    title: Test/AtCoder/abc477_g.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/agc002_d.test.cpp
    title: Test/AtCoder/agc002_d.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/arc197_d.test.cpp
    title: Test/AtCoder/arc197_d.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/AtCoder/nikkei2019_qual_e.test.cpp
    title: Test/AtCoder/nikkei2019_qual_e.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/CF/ECR167-F.test.cpp
    title: Test/CF/ECR167-F.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/LC/incremental_scc.test.cpp
    title: Test/LC/incremental_scc.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/LC/lca/OfflineLowestCommonAncestor.test.cpp
    title: Test/LC/lca/OfflineLowestCommonAncestor.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/LC/unionfind.test.cpp
    title: Test/LC/unionfind.test.cpp
  - icon: ':heavy_check_mark:'
    path: Test/vnoi/icpc26_re_m.test.cpp
    title: Test/vnoi/icpc26_re_m.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp\"\
    \n\n#line 2 \"Src/Template/TypeAlias.hpp\"\n\n#include <cstdint>\n#include <cstddef>\n\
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
    \ std::vector<i32> data_;\n};\n\n} // namespace zawa\n"
  code: "#pragma once\n\n#include \"../../Template/TypeAlias.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <numeric>\n#include <vector>\n#include <concepts>\n\
    #include <optional>\n\nnamespace zawa {\n\nclass DisjointSetUnion {\npublic:\n\
    \n    DisjointSetUnion() = default;\n\n    DisjointSetUnion(usize n) : n_{n},\
    \ comps_{n}, data_(n, -1) {\n        data_.shrink_to_fit();\n    }\n    \n   \
    \ u32 leader(u32 v) {\n        return data_[v] < 0 ? v : static_cast<u32>(data_[v]\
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
    \ std::vector<i32> data_;\n};\n\n} // namespace zawa\n"
  dependsOn:
  - Src/Template/TypeAlias.hpp
  isVerificationFile: false
  path: Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
  requiredBy:
  - Src/DataStructure/DisjointSetUnion/DSUMergeTree.hpp
  - Src/DataStructure/DisjointSetUnion/MonoidDSU.hpp
  - Src/Graph/Tree/OfflineLowestCommonAncestor.hpp
  - Src/Graph/Tree/MoonTree.hpp
  timestamp: '2026-09-30 13:13:45+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - Test/AOJ/2559.test.cpp
  - Test/vnoi/icpc26_re_m.test.cpp
  - Test/LC/lca/OfflineLowestCommonAncestor.test.cpp
  - Test/LC/incremental_scc.test.cpp
  - Test/LC/unionfind.test.cpp
  - Test/CF/ECR167-F.test.cpp
  - Test/AtCoder/arc197_d.test.cpp
  - Test/AtCoder/abc477_g.test.cpp
  - Test/AtCoder/abc451_g.test.cpp
  - Test/AtCoder/agc002_d.test.cpp
  - Test/AtCoder/nikkei2019_qual_e.test.cpp
  - Test/AtCoder/abc451_f.test.cpp
  - Test/AtCoder/abc314_f.test.cpp
documentation_of: Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
layout: document
redirect_from:
- /library/Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
- /library/Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp.html
title: Src/DataStructure/DisjointSetUnion/DisjointSetUnion.hpp
---
