#include <bits/stdc++.h>
using namespace std;

using int64 = long long;
using i128 = __int128_t;

static int64 FACT[19];
static int64 POW10_[19];
static i128 DIGIT_POW[10][19];

inline int64 countAllPermutations(const array<int, 9>& freq, int n) {
    int64 ret = FACT[n];
    for (int c : freq) ret /= FACT[c];
    return ret;
}

inline int64 countPermutationsUpTo(const array<int, 9>& freq, int n, int64 value) {
    if (value <= 0) return 0;

    string s = to_string(value);
    int m = (int)s.size();

    if (n < m) return countAllPermutations(freq, n);
    if (n > m) return 0;

    array<int, 9> cur = freq;

    int64 totalPerm = FACT[n];
    for (int c : cur) totalPerm /= FACT[c];

    int64 ret = 0;
    int rem = n;

    for (char ch : s) {
        int lim = ch - '0';
        int up = min(9, lim - 1);

        if (up >= 1) {
            for (int d = 1; d <= up; ++d) {
                int cnt = cur[d - 1];
                if (cnt > 0) {
                    // 현재 multiset permutation 중 첫 자리에 d를 고정한 경우의 수
                    ret += totalPerm * cnt / rem;
                }
            }
        }

        if (lim < 1 || lim > 9) return ret;

        int idx = lim - 1;
        int cnt = cur[idx];
        if (cnt == 0) return ret;

        totalPerm = totalPerm * cnt / rem;
        --cur[idx];
        --rem;
    }

    return ret + 1;
}

int64 solveUpTo(int64 N) {
    if (N < 1) return 0;

    int64 ans = 0;
    array<int, 9> freq{};

    for (int len = 1; len <= 18; ++len) {
        int64 limitProd = N / POW10_[len - 1];
        if (limitProd == 0) break;

        auto dfs = [&](auto&& self, int digit, int left, i128 prod) -> void {
            if (digit == 1) {
                freq[0] = left;
                ans += countPermutationsUpTo(freq, len, (int64)(N / (int64)prod));
                freq[0] = 0;
                return;
            }

            int idx = digit - 1;

            int maxUse = left;
            while (maxUse > 0 && prod * DIGIT_POW[digit][maxUse] > (i128)limitProd) {
                --maxUse;
            }

            for (int c = 0; c <= maxUse; ++c) {
                freq[idx] = c;
                self(self, digit - 1, left - c, prod * DIGIT_POW[digit][c]);
            }
            freq[idx] = 0;
        };

        dfs(dfs, 9, len, 1);
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    FACT[0] = 1;
    for (int i = 1; i <= 18; ++i) FACT[i] = FACT[i - 1] * i;

    POW10_[0] = 1;
    for (int i = 1; i <= 18; ++i) POW10_[i] = POW10_[i - 1] * 10LL;

    for (int d = 0; d <= 9; ++d) {
        DIGIT_POW[d][0] = 1;
        for (int c = 1; c <= 18; ++c) {
            DIGIT_POW[d][c] = DIGIT_POW[d][c - 1] * d;
        }
    }

    int64 A, B;
    cin >> A >> B;

    cout << solveUpTo(B) - solveUpTo(A - 1) << '\n';
    return 0;
}