#pragma once
#include <vector>
#include <string>

// DP was the hardest topic, these are my practice implementations
long long fibDP(int n);   // memoized version
int knapsack(std::vector<int> weights, std::vector<int> values, int capacity);
int longestIncreasingSubsequence(std::vector<int> arr);
int coinChange(std::vector<int> coins, int amount);
int editDistance(std::string a, std::string b);
