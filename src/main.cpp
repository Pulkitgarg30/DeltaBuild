#include <iostream>
#include <vector>
#include "math_utils.h"
#include "divisors.h"
#include "sorting.h"
#include "matrix.h"
#include "graph.h"
#include "linked_list.h"
#include "string_utils.h"
#include "stack_queue.h"
#include "binary_tree.h"
#include "dynamic_prog.h"
#include "math_advanced.h"
#include "file_utils.h"

void printArr(const std::vector<int>& arr) {
    for (int x : arr) std::cout << x << " ";
    std::cout << "\n";
}

int main() {
    std::cout << "=== ForgeX Demo App ===\n\n";

    // ── Original math utils ───────────────────────────────────────────────────
    std::cout << "-- Math Utils --\n";
    std::cout << "fib(10) = " << fibonacci(10) << "\n";
    std::cout << "7! = " << factorial(7) << "\n";
    std::cout << "isPrime(17) = " << (isPrime(17) ? "yes" : "no") << "\n";

    // ── Divisors ──────────────────────────────────────────────────────────────
    std::cout << "\n-- Divisors --\n";
    std::cout << "Divisors of 28: ";
    for (int d : getDivisors(28)) std::cout << d << " ";
    std::cout << "\nisPerfect(28) = " << (isPerfectNumber(28) ? "yes" : "no") << "\n";

    // ── Sorting ───────────────────────────────────────────────────────────────
    std::cout << "\n-- Sorting --\n";
    std::vector<int> arr = {64, 34, 25, 12, 22, 11, 90};
    std::vector<int> tmp;

    tmp = arr; bubbleSort(tmp);    std::cout << "Bubble:    "; printArr(tmp);
    tmp = arr; selectionSort(tmp); std::cout << "Selection: "; printArr(tmp);
    tmp = arr; insertionSort(tmp); std::cout << "Insertion: "; printArr(tmp);
    tmp = arr; mergeSort(tmp);     std::cout << "Merge:     "; printArr(tmp);
    tmp = arr; quickSort(tmp);     std::cout << "Quick:     "; printArr(tmp);

    // ── Matrix ────────────────────────────────────────────────────────────────
    std::cout << "\n-- Matrix --\n";
    Matrix A(2, 2), B(2, 2);
    A.data = {{1, 2}, {3, 4}};
    B.data = {{5, 6}, {7, 8}};
    std::cout << "A * B =\n";
    A.multiply(B).print();
    std::cout << "Transpose of A =\n";
    A.transpose().print();

    // ── Graph ─────────────────────────────────────────────────────────────────
    std::cout << "\n-- Graph --\n";
    Graph g(5);
    g.addEdge(0, 1); g.addEdge(0, 2);
    g.addEdge(1, 3); g.addEdge(2, 4);
    g.printAdjList();
    g.BFS(0);
    g.DFS(0);
    std::cout << "Has cycle: " << (g.hasCycle() ? "yes" : "no") << "\n";

    // ── Linked List ───────────────────────────────────────────────────────────
    std::cout << "\n-- Linked List --\n";
    LinkedList ll;
    ll.insert(1); ll.insert(2); ll.insert(3); ll.insert(4);
    ll.print();
    ll.deleteNode(2);
    ll.print();
    ll.reverse();
    ll.print();
    std::cout << "Has cycle: " << (ll.hasCycle() ? "yes" : "no") << "\n";

    // ── String Utils ──────────────────────────────────────────────────────────
    std::cout << "\n-- String Utils --\n";
    std::cout << "isPalindrome(\"racecar\"): " << (isPalindrome("racecar") ? "yes" : "no") << "\n";
    std::cout << "reverseWords(\"hello world foo\"): " << reverseWords("hello world foo") << "\n";
    std::cout << "LCS(\"ABCBDAB\", \"BDCABA\"): " << longestCommonSubsequence("ABCBDAB", "BDCABA") << "\n";
    std::cout << "countOccurrences(\"abababab\", \"ab\"): " << countOccurrences("abababab", "ab") << "\n";
    std::cout << "compress(\"aaabbbccdddd\"): " << compress("aaabbbccdddd") << "\n";

    // ── Stack & Queue ─────────────────────────────────────────────────────────
    std::cout << "\n-- Stack & Queue --\n";
    Stack stk;
    stk.push(10); stk.push(20); stk.push(30);
    std::cout << "Stack peek: " << stk.peek() << ", pop: " << stk.pop() << "\n";

    Queue q;
    q.enqueue(1); q.enqueue(2); q.enqueue(3);
    std::cout << "Queue dequeue: " << q.dequeue() << ", " << q.dequeue() << "\n";

    MinStack ms;
    ms.push(5); ms.push(3); ms.push(7); ms.push(2);
    std::cout << "MinStack getMin: " << ms.getMin() << "\n";

    // ── Binary Tree ───────────────────────────────────────────────────────────
    std::cout << "\n-- Binary Tree --\n";
    BinaryTree bt;
    for (int v : {5, 3, 7, 1, 4, 6, 8}) bt.insert(v);
    std::cout << "Inorder:   "; bt.inorder();
    std::cout << "Preorder:  "; bt.preorder();
    std::cout << "Postorder: "; bt.postorder();
    std::cout << "Height: " << bt.height() << "\n";
    std::cout << "Balanced: " << (bt.isBalanced() ? "yes" : "no") << "\n";
    std::cout << "LCA(1,4): " << bt.lowestCommonAncestor(1, 4) << "\n";

    // ── Dynamic Programming ───────────────────────────────────────────────────
    std::cout << "\n-- Dynamic Programming --\n";
    std::cout << "fibDP(40) = " << fibDP(40) << "\n";
    std::cout << "knapsack([1,2,3],[10,15,40], cap=6): "
              << knapsack({1,2,3},{10,15,40},6) << "\n";
    std::cout << "LIS([10,9,2,5,3,7,101,18]): "
              << longestIncreasingSubsequence({10,9,2,5,3,7,101,18}) << "\n";
    std::cout << "coinChange([1,5,10], 27): " << coinChange({1,5,10}, 27) << "\n";
    std::cout << "editDistance(\"kitten\",\"sitting\"): " << editDistance("kitten","sitting") << "\n";

    // ── Math Advanced ─────────────────────────────────────────────────────────
    std::cout << "\n-- Math Advanced --\n";
    std::cout << "gcd(48,18) = " << gcd(48,18) << "\n";
    std::cout << "lcm(12,15) = " << lcm(12,15) << "\n";
    std::cout << "power(2,10,1000) = " << power(2,10,1000) << "\n";
    std::cout << "nCr(10,3) = " << nCr(10,3) << "\n";
    auto primes = sieve(50);
    std::cout << "Primes up to 50: ";
    for (int i = 2; i <= 50; i++) if (primes[i]) std::cout << i << " ";
    std::cout << "\n";

    // ── File Utils ────────────────────────────────────────────────────────────
    std::cout << "\n-- File Utils --\n";
    writeFile("test_output.txt", "hello\nworld\nforgex\n");
    std::cout << "Lines in test_output.txt: " << countLines("test_output.txt") << "\n";
    std::cout << "Search 'forgex': " << (searchInFile("test_output.txt","forgex") ? "found" : "not found") << "\n";
    copyFile("test_output.txt", "test_copy.txt");
    std::cout << "Copied file lines: " << countLines("test_copy.txt") << "\n";

    return 0;
}
