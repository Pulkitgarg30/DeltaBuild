#include "stack_queue.h"
#include <stdexcept>

// implemented these from scratch to understand internals

// ── Stack ─────────────────────────────────────────────────────────────────────

Stack::Stack() : top(-1) {}

void Stack::push(int val) {
    if (top >= 999) throw std::overflow_error("Stack overflow");
    arr[++top] = val;
}

int Stack::pop() {
    if (isEmpty()) throw std::underflow_error("Stack underflow");
    return arr[top--];
}

int Stack::peek() {
    if (isEmpty()) throw std::underflow_error("Stack is empty");
    return arr[top];
}

bool Stack::isEmpty() {
    return top == -1;
}

// ── Queue (using two stacks) ──────────────────────────────────────────────────

void Queue::enqueue(int val) {
    s1.push(val);
}

int Queue::dequeue() {
    if (isEmpty()) throw std::underflow_error("Queue is empty");
    if (s2.empty()) {
        while (!s1.empty()) {
            s2.push(s1.top());
            s1.pop();
        }
    }
    int val = s2.top();
    s2.pop();
    return val;
}

bool Queue::isEmpty() {
    return s1.empty() && s2.empty();
}

// ── MinStack ──────────────────────────────────────────────────────────────────

void MinStack::push(int val) {
    main_s.push(val);
    if (min_s.empty() || val <= min_s.top())
        min_s.push(val);
}

void MinStack::pop() {
    if (main_s.empty()) throw std::underflow_error("MinStack is empty");
    if (main_s.top() == min_s.top())
        min_s.pop();
    main_s.pop();
}

int MinStack::getMin() {
    if (min_s.empty()) throw std::underflow_error("MinStack is empty");
    return min_s.top();
}
