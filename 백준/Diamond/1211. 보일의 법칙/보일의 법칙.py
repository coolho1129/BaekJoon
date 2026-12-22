import sys

input = sys.stdin.readline

# factorial
FACT = [1] * 19
for i in range(1, 19):
    FACT[i] = FACT[i - 1] * i

# d^c
POW = [[1] * 19 for _ in range(10)]
for d in range(2, 10):
    p = 1
    for c in range(1, 19):
        p *= d
        POW[d][c] = p

# 10^(L-1)
POW10 = [1] * 19
for i in range(1, 19):
    POW10[i] = POW10[i - 1] * 10


def count_all_permutations(freq, n):
    ret = FACT[n]
    for c in freq:
        ret //= FACT[c]
    return ret


def count_permutations_upto(freq, n, value):
    if value <= 0:
        return 0

    s = str(value)
    m = len(s)

    if n < m:
        return count_all_permutations(freq, n)
    if n > m:
        return 0

    cur = freq[:]  # 9개라 복사 부담 작음

    fact = FACT
    total_perm = fact[n]
    for c in cur:
        total_perm //= fact[c]

    ret = 0
    rem = n

    for ch in s:
        lim = ord(ch) - 48
        up = lim - 1
        if up > 9:
            up = 9

        if up >= 1:
            # 현재 자리에서 lim보다 작은 숫자를 놓는 경우
            # 경우의 수 = total_perm * cnt / rem
            tp = total_perm
            rr = rem
            for d in range(1, up + 1):
                cnt = cur[d - 1]
                if cnt:
                    ret += tp * cnt // rr

        if lim < 1 or lim > 9:
            return ret

        idx = lim - 1
        cnt = cur[idx]
        if cnt == 0:
            return ret

        total_perm = total_perm * cnt // rem
        cur[idx] = cnt - 1
        rem -= 1

    return ret + 1


def count_self_product_upto(N):
    if N < 1:
        return 0

    ans = 0
    freq = [0] * 9
    pow_tbl = POW

    for length in range(1, 19):
        limit_prod = N // POW10[length - 1]
        if limit_prod == 0:
            break

        def dfs(digit, left, prod):
            nonlocal ans

            if digit == 1:
                freq[0] = left
                ans += count_permutations_upto(freq, length, N // prod)
                freq[0] = 0
                return

            idx = digit - 1

            max_use = left
            pd = pow_tbl[digit]
            while max_use > 0 and prod * pd[max_use] > limit_prod:
                max_use -= 1

            base_prod = prod
            for c in range(max_use + 1):
                freq[idx] = c
                dfs(digit - 1, left - c, base_prod * pd[c])
            freq[idx] = 0

        dfs(9, length, 1)

    return ans


def main():
    A, B = map(int, input().split())
    print(count_self_product_upto(B) - count_self_product_upto(A - 1))


if __name__ == "__main__":
    main()