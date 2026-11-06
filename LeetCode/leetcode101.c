
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

bool comparar(struct TreeNode* esquerda, struct TreeNode* direita) {

    if (esquerda == NULL && direita == NULL) {
        return true;
    }

    if (esquerda == NULL || direita == NULL) {
        return false;
    }

    if (esquerda->val != direita->val) {
        return false;
    }

    return comparar(esquerda->left, direita->right) &&
           comparar(esquerda->right, direita->left);
}

bool isSymmetric(struct TreeNode* root) {

    if (root == NULL) {
        return true;
    }

    return comparar(root->left, root->right);
}

int main() {

    struct TreeNode n3 = {3, NULL, NULL};
    struct TreeNode n4 = {4, NULL, NULL};
    struct TreeNode n2 = {2, &n3, &n4};

    struct TreeNode n3b = {3, NULL, NULL};
    struct TreeNode n4b = {4, NULL, NULL};
    struct TreeNode n2b = {2, &n4b, &n3b};

    struct TreeNode raiz = {1, &n2, &n2b};

    if (isSymmetric(&raiz)) {
        printf("true\n");
    } else {
        printf("false\n");
    }

    return 0;
}
