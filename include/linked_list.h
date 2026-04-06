#pragma once

// classic linked list, first data structure i implemented
struct Node {
    int val;
    Node* next;
    Node(int v) : val(v), next(nullptr) {}
};

class LinkedList {
    Node* head;
public:
    LinkedList();
    ~LinkedList();
    void insert(int val);
    void deleteNode(int val);
    void reverse();
    bool hasCycle();
    void print();
};
