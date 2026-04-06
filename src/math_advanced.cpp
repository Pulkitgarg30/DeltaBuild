#include "math_advanced.h"
#include <vector>
#include <unordered_map>

// number theory stuff from competitive programming

int gcd(int a, int b) {
    while (b) { a %= b; std::swap(a, b); }
    return a;
}

int lcm(int a, int b) {
    return (a / gcd(a, b)) * b; // divide first to avoid overflow
}

std::vector<bool> sieve(int limit) {
    std::vector<bool> isPrime(limit + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i * i <= limit; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= limit; j += i)
                isPrime[j] = false;
        }
    }
    return isPrime;
}

// fast modular exponentiation
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

// Pascal's triangle with memoization
static std::unordered_map<int, long long> ncrMemo;

long long nCr(int n, int r) {
    if (r == 0 || r == n) return 1;
    if (r > n) return 0;
    int key = n * 1000 + r;
    if (ncrMemo.count(key)) return ncrMemo[key];
    return ncrMemo[key] = nCr(n - 1, r - 1) + nCr(n - 1, r);
}
