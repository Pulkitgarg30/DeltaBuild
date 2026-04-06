#include "graph.h"
#include <iostream>
#include <queue>
#include <vector>

// graph traversal from algorithms class

Graph::Graph(int vertices) : vertices(vertices) {
    adjList.resize(vertices);
}

void Graph::addEdge(int u, int v) {
    adjList[u].push_back(v);
    adjList[v].push_back(u); // undirected graph
}

void Graph::BFS(int start) {
    std::vector<bool> visited(vertices, false);
    std::queue<int> q;
    visited[start] = true;
    q.push(start);

    std::cout << "BFS: ";
    while (!q.empty()) {
        int node = q.front(); q.pop();
        std::cout << node << " ";
        for (int neighbor : adjList[node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    std::cout << "\n";
}

bool Graph::dfsHelper(int v, std::vector<bool>& visited) {
    visited[v] = true;
    std::cout << v << " ";
    for (int neighbor : adjList[v])
        if (!visited[neighbor])
            dfsHelper(neighbor, visited);
    return true;
}

void Graph::DFS(int start) {
    std::vector<bool> visited(vertices, false);
    std::cout << "DFS: ";
    dfsHelper(start, visited);
    std::cout << "\n";
}

bool Graph::cycleHelper(int v, std::vector<bool>& visited, int parent) {
    visited[v] = true;
    for (int neighbor : adjList[v]) {
        if (!visited[neighbor]) {
            if (cycleHelper(neighbor, visited, v))
                return true;
        } else if (neighbor != parent) {
            return true; // back edge found
        }
    }
    return false;
}

bool Graph::hasCycle() {
    std::vector<bool> visited(vertices, false);
    for (int i = 0; i < vertices; i++)
        if (!visited[i])
            if (cycleHelper(i, visited, -1))
                return true;
    return false;
}

void Graph::printAdjList() {
    std::cout << "Adjacency List:\n";
    for (int i = 0; i < vertices; i++) {
        std::cout << "  " << i << " -> ";
        for (int neighbor : adjList[i])
            std::cout << neighbor << " ";
        std::cout << "\n";
    }
}
