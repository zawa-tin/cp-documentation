#pragma once

#include "../../Template/TypeAlias.hpp"
#include "./DisjointSetUnion.hpp"

#include <cassert>
#include <numeric>
#include <vector>

namespace zawa {

class DSUMergeTree {
private:

    struct Node {
        i32 left=-1,right=-1,par=-1;
    };

public:

    DSUMergeTree()=default;

    explicit DSUMergeTree(usize N) : m_n{N},m_dsu(N),m_pos(N),m_nodes(N) {
        std::iota(m_pos.begin(),m_pos.end(),0);
    }

    inline usize size() const noexcept {
        return m_n;
    }

    inline usize treeSize() const noexcept {
        return m_nodes.size();
    }

    template <class F>
    void merge(u32 u,u32 v,F f) {
        assert(u < size());
        assert(v < size());
        auto x=m_pos[m_dsu.leader(u)],y=m_pos[m_dsu.leader(v)];
        const usize nd=m_nodes.size();
        f(nd,x,y);
        if (x == y) {
            m_nodes[x].par=nd;
            m_nodes.push_back({(i32)x,-1,-1});
        }
        else {
            m_dsu.merge(u,v);
            m_nodes[x].par=m_nodes[y].par=nd;
            m_nodes.push_back({(i32)x,(i32)y,-1});
        }
        m_pos[m_dsu.leader(u)]=nd;
    }

    void merge(u32 u,u32 v) {
        assert(u < size());
        assert(v < size());
        merge(u,v,[](u32,u32,u32){});
    }

    bool same(u32 u,u32 v) {
        assert(u < size());
        assert(v < size());
        return m_dsu.same(u,v);
    }

    u32 root(u32 v) {
        assert(v < size());
        return m_pos[m_dsu.leader(v)]; 
    }

    inline usize components() const noexcept {
        return m_dsu.components();
    }

    inline i32 left(u32 v) const noexcept {
        assert(v<treeSize());
        return m_nodes[v].left;
    }

    inline i32 right(u32 v) const noexcept {
        assert(v<treeSize());
        return m_nodes[v].right;
    }

    inline i32 par(u32 v) const noexcept {
        assert(v<treeSize());
        return m_nodes[v].par;
    }

    u32 time(u32 v) const {
        assert(v<treeSize());
        return v<size()?0:v-size()+1;
    }

    template <class F>
    void topDown(F f) const {
        for (usize i = treeSize() ; i-- ; ) 
            f(i);
    }

    template <class F>
    void bottomUp(F f) const {
        for (usize i = 0 ; i < treeSize() ; i++)
            f(i);
    }

    template <std::integral T>
    std::vector<T> roots() const {
        std::vector<T> res;
        for (usize i = 0 ; i < treeSize() ; i++)
            if (m_nodes[i].par==-1)
                res.push_back(static_cast<T>(i));
        return res;
    }

    template <std::integral T>
    std::vector<std::vector<T>> graph() const {
        std::vector<std::vector<T>> res(treeSize());
        auto addEdge=[&](T u,T v) {
            res[u].push_back(v);
            res[v].push_back(u);
        };
        for (usize i = 0 ; i < treeSize() ; i++) 
                if (m_nodes[i].par!=-1)
                    addEdge(static_cast<T>(m_nodes[i].par),static_cast<T>(i));
        return res;
    }

private:

    usize m_n{};

    DisjointSetUnion m_dsu;
    
    std::vector<u32> m_pos;

    std::vector<Node> m_nodes;
};

} // namespace zawa
