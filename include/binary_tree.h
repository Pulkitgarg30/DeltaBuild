#pragma once

// tree problems always show up in interviews
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

class BinaryTree {
    TreeNode* root;

    void inorderHelper(TreeNode* node);
    void preorderHelper(TreeNode* node);
    void postorderHelper(TreeNode* node);
    int heightHelper(TreeNode* node);
    bool isBalancedHelper(TreeNode* node);
    TreeNode* lcaHelper(TreeNode* node, int a, int b);
    void destroyTree(TreeNode* node);

public:
    BinaryTree();
    ~BinaryTree();
    void insert(int val);
    void inorder();
    void preorder();
    void postorder();
    int height();
    bool isBalanced();
    int lowestCommonAncestor(int a, int b);
};
