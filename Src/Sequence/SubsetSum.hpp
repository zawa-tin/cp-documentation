#pragma once

#include "../Template/TypeAlias.hpp"

#include <algorithm>
#include <concepts>
#include <cassert>
#include <iterator>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

namespace zawa {

template <std::signed_integral T>
class SubsetSum {
public:

    SubsetSum() : m_pos{0},m_neg{0},m_nonzero{-1},m_a{},m_dp(1),m_ep(1),m_latest{0},m_next{} {}

    SubsetSum(const std::vector<T>& a) : SubsetSum() {
        usize pos=0,neg=0;
        for (T x : a) {
            if (x>=0)
                pos+=x;
            else
                neg+=-x;
        }
        m_a.reserve(a.size());
        m_dp.reserve(pos+1);
        m_ep.reserve(neg+1);
        for (T x : a)
            addInternal(x);
    }

    void add(T x) {
        addInternal(x);
    }

    i32 operator[](T x) const {
        if (x >= 0)
            return static_cast<usize>(x)<=m_pos?m_dp[x]:-1;
        else
            return static_cast<usize>(-x)<=m_neg?m_ep[-x]:-1;
    }

    inline usize aSize() const noexcept {
        return m_a.size();
    }

    inline T a(usize i) const noexcept {
        assert(i<aSize());
        return m_a[i];
    }

    bool can(T x) const {
        return (*this)[x]!=-1;
    }

    std::optional<std::vector<i32>> recover(T x) const {
        if (!can(x))
            return std::nullopt;
        std::vector<i32> res;
        while (x!=0) {
            i32 i=(*this)[x]-1;
            assert(i>=0);
            res.push_back(i);
            x-=m_a[i];
        }
        std::ranges::reverse(res);
        return res;
    }

private:

    usize m_pos=0,m_neg=0;

    i32 m_nonzero=-1;

    std::vector<T> m_a;

    std::vector<i32> m_dp,m_ep;

    std::vector<T> m_latest,m_next;

    i32& dp(T x) {
        return x>=0?m_dp[x]:m_ep[-x];
    }

    void addInternal(T x) {
        if (x==0) {
            m_a.push_back(x);
            return;
        }
        const T l=-static_cast<T>(m_neg)+x;
        const T r=static_cast<T>(m_pos)+x;
        if (x>=0) {
            m_pos+=x;
            m_dp.resize(m_pos+1,-1);
        }
        else {
            m_neg+=-x;
            m_ep.resize(m_neg+1,-1);
        }
        if (m_nonzero==-1) {
            (x>=0?m_dp[x]:m_ep[-x])=std::ssize(m_a)+1;
            m_latest=std::vector<T>{x};
            m_nonzero=std::ssize(m_a);
            m_a.push_back(x);
            return;
        }
        const i32 idx=std::ssize(m_a)+1;
        const T diff=m_a[m_nonzero];
        auto isNew=[&](T s)->bool{
            if (s<l or r<s or dp(s)!=-1)
                return false;
            const i32 v=dp(s-x);
            return v!=-1 and v!=idx;
        };
        m_next.clear();
        auto upd=[&](T s)->void{
            while (isNew(s)) {
                m_next.push_back(s);
                dp(s)=idx;
                s+=diff;
            }
        };
        const T sum=static_cast<T>(m_pos)-static_cast<T>(m_neg);
        for (T y : m_latest){
            upd(y+diff);
            upd(sum-y);
        }
        m_latest.swap(m_next);
        m_nonzero=std::ssize(m_a);
        m_a.push_back(x);
    }
};

} // namespace zawa
