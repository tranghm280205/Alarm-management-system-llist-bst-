#ifndef TREE_H
#define TREE_H

#include "models.h"

//cấu trúc cây
typedef struct TreeNode {
    Alarm data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

//khai báo hàm
TreeNode* createTreeNode(Alarm a);
TreeNode* insertBST(TreeNode* root, Alarm a);
TreeNode* searchBST(TreeNode* root, int id);
void      inorderPrint(TreeNode* root);
void      freeTree(TreeNode* root);

#endif