#pragma once
#include <vector>

// graph traversal from algorithms class
class Graph {
    int vertices;
    std::vector<std::vector<int>> adjList;

    bool dfsHelper(int v, std::vector<bool>& visited);
    bool cycleHelper(int v, std::vector<bool>& visited, int parent);

public:
    Graph(int vertices);
    void addEdge(int u, int v);
    void BFS(int start);
    void DFS(int start);
    bool hasCycle();
    void printAdjList();
};
