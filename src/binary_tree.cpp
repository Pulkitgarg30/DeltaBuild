#include "binary_tree.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>

// tree problems always show up in interviews

BinaryTree::BinaryTree() : root(nullptr) {}

void BinaryTree::destroyTree(TreeNode* node) {
    if (!node) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

BinaryTree::~BinaryTree() { destroyTree(root); }

void BinaryTree::insert(int val) {
    TreeNode* newNode = new TreeNode(val);
    if (!root) { root = newNode; return; }
    // simple BST insert
    TreeNode* cur = root;
    while (true) {
        if (val < cur->val) {
            if (!cur->left) { cur->left = newNode; return; }
            cur = cur->left;
        } else {
            if (!cur->right) { cur->right = newNode; return; }
            cur = cur->right;
        }
    }
}

void BinaryTree::inorderHelper(TreeNode* node) {
    if (!node) return;
    inorderHelper(node->left);
    std::cout << node->val << " ";
    inorderHelper(node->right);
}

void BinaryTree::preorderHelper(TreeNode* node) {
    if (!node) return;
    std::cout << node->val << " ";
    preorderHelper(node->left);
    preorderHelper(node->right);
}

void BinaryTree::postorderHelper(TreeNode* node) {
    if (!node) return;
    postorderHelper(node->left);
    postorderHelper(node->right);
    std::cout << node->val << " ";
}

void BinaryTree::inorder()   { inorderHelper(root);   std::cout << "\n"; }
void BinaryTree::preorder()  { preorderHelper(root);  std::cout << "\n"; }
void BinaryTree::postorder() { postorderHelper(root); std::cout << "\n"; }

int BinaryTree::heightHelper(TreeNode* node) {
    if (!node) return 0;
    return 1 + std::max(heightHelper(node->left), heightHelper(node->right));
}

int BinaryTree::height() { return heightHelper(root); }

bool BinaryTree::isBalancedHelper(TreeNode* node) {
    if (!node) return true;
    int lh = heightHelper(node->left);
    int rh = heightHelper(node->right);
    if (std::abs(lh - rh) > 1) return false;
    return isBalancedHelper(node->left) && isBalancedHelper(node->right);
}

bool BinaryTree::isBalanced() { return isBalancedHelper(root); }

TreeNode* BinaryTree::lcaHelper(TreeNode* node, int a, int b) {
    if (!node) return nullptr;
    if (node->val == a || node->val == b) return node;
    TreeNode* left  = lcaHelper(node->left, a, b);
    TreeNode* right = lcaHelper(node->right, a, b);
    if (left && right) return node;
    return left ? left : right;
}

int BinaryTree::lowestCommonAncestor(int a, int b) {
    TreeNode* lca = lcaHelper(root, a, b);
    if (!lca) throw std::runtime_error("LCA not found");
    return lca->val;
}
