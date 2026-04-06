#include "string_utils.h"
#include <algorithm>
#include <sstream>
#include <vector>

// string problems from leetcode practice

bool isPalindrome(std::string s) {
    int l = 0, r = s.size() - 1;
    while (l < r) {
        if (s[l] != s[r]) return false;
        l++; r--;
    }
    return true;
}

std::string reverseWords(std::string s) {
    std::istringstream iss(s);
    std::vector<std::string> words;
    std::string word;
    while (iss >> word) words.push_back(word);
    std::reverse(words.begin(), words.end());
    std::string result;
    for (int i = 0; i < (int)words.size(); i++) {
        if (i) result += " ";
        result += words[i];
    }
    return result;
}

// classic DP approach
std::string longestCommonSubsequence(std::string a, std::string b) {
    int m = a.size(), n = b.size();
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            if (a[i-1] == b[j-1]) dp[i][j] = dp[i-1][j-1] + 1;
            else dp[i][j] = std::max(dp[i-1][j], dp[i][j-1]);

    // backtrack to get the actual string
    std::string lcs;
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (a[i-1] == b[j-1]) { lcs += a[i-1]; i--; j--; }
        else if (dp[i-1][j] > dp[i][j-1]) i--;
        else j--;
    }
    std::reverse(lcs.begin(), lcs.end());
    return lcs;
}

// KMP-style count
int countOccurrences(std::string text, std::string pattern) {
    int count = 0;
    size_t pos = 0;
    while ((pos = text.find(pattern, pos)) != std::string::npos) {
        count++;
        pos++;
    }
    return count;
}

// run-length encoding
std::string compress(std::string s) {
    if (s.empty()) return "";
    std::string result;
    int count = 1;
    for (int i = 1; i <= (int)s.size(); i++) {
        if (i < (int)s.size() && s[i] == s[i-1]) {
            count++;
        } else {
            result += s[i-1];
            if (count > 1) result += std::to_string(count);
            count = 1;
        }
    }
    return result.size() < s.size() ? result : s;
}
