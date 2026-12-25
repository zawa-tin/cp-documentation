#pragma once

#include "./PrimeFactorize.hpp"

#include <cassert>
#include <concepts>
#include <random>

namespace zawa {

template <std::unsigned_integral T>
class MultiplicativeGroupModPrime{
public:

    explicit MultiplicativeGroupModPrime(T P) : m_P{P},m_fact{PrimeFactorize<T>(P-1)},m_g{0} {
        // TODO: 高速素数判定をライブラリ化したら、Pの素数かどうかをチェックする
        assert(P>=2);
    }

    inline T P() const noexcept{
        return m_P;
    }

    T pow(T a,T exp) const {
        a%=P();
        T res=1%P();
        for ( ; exp ; exp>>=1){
            if(exp&1)
                res=__uint128_t{res}*a%P();
            a=__uint128_t{a}*a%P();
        }
        return res;
    }

    T primitiveRoot(){
        return m_g?m_g:findRoot();
    }

    T order(T x){
        x%=P();
        assert(x%P());
        if (P()==2)
            return 1;
        const usize n=m_fact.size();
        if (m_prods.empty()){
            m_prods.resize(n<<1,1);
            for (usize i=0;i<n;i++)
                for (usize j=0;j<m_fact[i].exponent();j++)
                    m_prods[n+i]*=m_fact[i].factor();
            for (usize i=n;--i;)
                m_prods[i]=m_prods[i<<1|0]*m_prods[i<<1|1];
        }
        std::vector<T> pw(n<<1);
        pw[1]=x;
        for (usize i=1;i<n;i++){
            pw[i<<1|0]=pow(pw[i],m_prods[i<<1|1]);
            pw[i<<1|1]=pow(pw[i],m_prods[i<<1|0]);
        }
        T res=1;
        for (usize i=0;i<n;i++)
            while (pw[n+i]!=T{1}){
                res*=m_fact[i].factor();
                pw[n+i]=pow(pw[n+i],m_fact[i].factor());
            }
        return res;
    }

    inline std::vector<PrimeFactor<T>> factorize() const noexcept{
        return m_fact;
    }

private:

    T findRoot(){
        if (m_P==2)
            return m_g=1;
        else if (m_P==998244353)
            return m_g=3;
        else if (m_P==1000000007)
            return m_g=5;
        else{
            std::mt19937 mt{42};
            std::uniform_int_distribution<T> dist(1,P()-1);
            while (true){
                T g=dist(mt);
                bool ok=1;
                for (auto d:m_fact){
                    if (pow(g,(P()-1)/d.factor())==1)
                        ok=0;
                    if (!ok)
                        break;
                }
                if (ok)
                    return m_g=g;
            }
        }
    }

    T m_P;

    std::vector<PrimeFactor<T>> m_fact;

    std::vector<T> m_prods;

    T m_g=0;

};

} // namespace zawa
