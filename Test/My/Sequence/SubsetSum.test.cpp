#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../../Src/Sequence/SubsetSum.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>

using namespace std;
using namespace zawa;

void Check(const vector<int>& a) {
    int s = 0;
    for (int x : a)
        s += abs(x);

    // dp[s + t] is the first prefix length that can make t.
    vector<int> dp(2 * s + 1, -1);
    dp[s] = 0;
    SubsetSum<int> online;
    auto check = [&](const SubsetSum<int>& solver, int n, bool recover) {
        for (int t = -s - 1 ; t <= s + 1 ; t++) {
            const int expected = abs(t) > s ? -1 : dp[s + t];
            auto fail = [&](const char* reason) {
                cerr << reason << " n=" << n << " t=" << t
                     << " expected=" << expected << " actual=" << solver[t] << '\n';
                for (int x : a)
                    cerr << x << ' ';
                cerr << '\n';
                abort();
            };
            if (solver[t] != expected or solver.can(t) != (expected != -1))
                fail("DP mismatch");
            if (!recover)
                continue;
            const auto res = solver.recover(t);
            if (res.has_value() != (expected != -1))
                fail("Recovery availability mismatch");
            if (!res)
                continue;
            int sum = 0, prev = -1;
            for (int i : *res) {
                if (i <= prev or i >= n)
                    fail("Invalid index");
                sum += a[i];
                prev = i;
            }
            if (sum != t or prev + 1 != expected)
                fail("Invalid subsequence");
        }
    };

    const int n = static_cast<int>(a.size());
    check(online, 0, n == 0);
    for (int i = 0 ; i < n ; i++) {
        auto next = dp;
        for (int j = 0 ; j <= 2 * s ; j++) {
            if (dp[j] != -1 and next[j + a[i]] == -1)
                next[j + a[i]] = i + 1;
        }
        dp.swap(next);
        online.add(a[i]);
        check(online, i + 1, i + 1 == n);
    }
    check(SubsetSum<int>(a), n, true);
}

void StressTest(int maxN, int maxS, mt19937& mt) {
    for (int test = 0 ; test < 100 ; test++) {
        const int n = test % 10 == 0 ? maxN : uniform_int_distribution<int>(1, maxN)(mt);
        const int s = test % 10 == 0 ? maxS : uniform_int_distribution<int>(0, maxS)(mt);
        // Randomly partition s into n nonnegative parts, allowing zeros.
        vector<int> cuts{0, s};
        for (int i = 1 ; i < n ; i++)
            cuts.push_back(uniform_int_distribution<int>(0, s)(mt));
        ranges::sort(cuts);
        vector<int> a(n);
        for (int i = 0 ; i < n ; i++) {
            a[i] = cuts[i + 1] - cuts[i];
            if (mt() % 2)
                a[i] = -a[i];
        }
        Check(a);
    }
}

int main() {
    Check({});
    Check({0, 0, 0});
    Check({0, -3, 0, -3, 3, 0});
    Check({1, 1});
    Check({-1, -1});
    mt19937 mt{221};
    StressTest(10, 25, mt);
    StressTest(100, 1000, mt);

    int a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
