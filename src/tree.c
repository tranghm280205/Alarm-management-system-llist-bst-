#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"
#include "list.h"
#include "models.h"

TreeNode* createTreeNode(Alarm a)
{
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (newNode == NULL) {
        return NULL;
    }
    newNode->data = a;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

TreeNode* insertBST(TreeNode* root, Alarm a)
{
    if (root == NULL)
        return createTreeNode(a);

    if (a.id < root->data.id)
        root->left = insertBST(root->left, a);
    else
        root->right = insertBST(root->right, a);

    return root;
}

TreeNode* searchBST(TreeNode* root, int id)
{
    if (root == NULL || root->data.id == id)
        return root;

    if (id < root->data.id)
        return searchBST(root->left, id);

    return searchBST(root->right, id);
}

void inorderPrint(TreeNode* root)
{
    if (root == NULL) {
        return;
    }

    inorderPrint(root->left);
    printAlarm(root->data);
    inorderPrint(root->right);
}

void freeTree(TreeNode* root) {
    if (root == NULL) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}