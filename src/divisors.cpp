#include "divisors.h"

std::vector<int> getDivisors(int n) {
    std::vector<int> divs;
    for (int i = 1; i <= n; ++i)
        if (n % i == 0)
            divs.push_back(i);
    return divs;
}

int sumOfDivisors(int n) {
    int sum = 0;
    for (int i = 1; i <= n; ++i)
        if (n % i == 0)
            sum += i;
    return sum;
}

bool isPerfectNumber(int n) {
    if (n < 2) return false;
    int sum = 0;
    for (int i = 1; i < n; ++i)
        if (n % i == 0)
            sum += i;
    return sum == n;
}
