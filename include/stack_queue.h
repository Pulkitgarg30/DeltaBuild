#pragma once
#include <stack>
#include <stdexcept>

// implemented these from scratch to understand internals

class Stack {
    int arr[1000];
    int top;
public:
    Stack();
    void push(int val);
    int pop();
    int peek();
    bool isEmpty();
};

class Queue {
    std::stack<int> s1, s2;
public:
    void enqueue(int val);
    int dequeue();
    bool isEmpty();
};

class MinStack {
    std::stack<int> main_s;
    std::stack<int> min_s;
public:
    void push(int val);
    void pop();
    int getMin();
};
