#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../../Src/Sequence/InclusionExclusionTransform.hpp"

#include <bit>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>

using namespace std;
using namespace zawa;

// using i64 = long long;

mt19937_64 mt{0x8f3f73b5cf1c9adeULL};

vector<i64> NaiveInclusionExclusionTransform(int n, const vector<i64>& a) {
    const usize size = usize{1} << n;
    assert(a.size() == size);

    vector<i64> result(size);
    for (usize s = 1 ; s < size ; s++) {
        for (usize t = s ; t ; t = (t - 1) & s) {
            if (popcount(t) % 2 == 1)
                result[s] += a[t];
            else
                result[s] -= a[t];
        }
    }
    return result;
}

void Check(int n) {
    const usize size = usize{1} << n;
    vector<i64> original(size);
    for (usize i = 1 ; i < size ; i++)
        original[i] = static_cast<i64>(mt() % 2000001) - 1000000;

    vector<i64> transformed = original;
    InclusionExclusionTransform(n, transformed);

    const vector<i64> expected = NaiveInclusionExclusionTransform(n, original);
    if (transformed != expected) {
        cerr << "Mismatch with naive transform: n=" << n << '\n';
        cerr << "input: ";
        for (i64 x : original)
            cerr << x << ' ';
        cerr << "\nexpected: ";
        for (i64 x : expected)
            cerr << x << ' ';
        cerr << "\nactual: ";
        for (i64 x : transformed)
            cerr << x << ' ';
        cerr << '\n';
        assert(false);
    }

    InclusionExclusionTransform(n, transformed);
    if (transformed != original) {
        cerr << "Applying the transform twice did not restore the input: n=" << n << '\n';
        cerr << "input: ";
        for (i64 x : original)
            cerr << x << ' ';
        cerr << "\nafter two transforms: ";
        for (i64 x : transformed)
            cerr << x << ' ';
        cerr << '\n';
        assert(false);
    }
}

int main() {
    for (int n = 0 ; n <= 8 ; n++)
        for (int t = 0 ; t < 500 ; t++)
            Check(n);

    for (int n = 9 ; n <= 14 ; n++) {
        const int tests = mt() % 5 + 1;
        for (int t = 0 ; t < tests ; t++)
            Check(n);
    }

    int a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
