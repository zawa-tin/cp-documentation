#pragma once

#include "SubsetTransform.hpp"

#include <bit>

namespace zawa {

template <class T>
void InclusionExclusionTransform(usize n,std::vector<T>& a) {
    if (a.size())
        a[0]=0;
    for (usize i = 1 ; i < a.size() ; i++)
        if (std::popcount(i)%2==0)
            a[i]*=-1;
    SubsetZetaTransform(n,a);
}

} // namespace zawa
