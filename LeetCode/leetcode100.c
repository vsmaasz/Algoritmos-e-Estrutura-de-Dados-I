
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

bool isSameTree(struct TreeNode* p, struct TreeNode* q) {
    if (p == NULL && q == NULL) {
        return true;
    }

    if (p == NULL || q == NULL) {
        return false;
    }

    if (p->val != q->val) {
        return false;
    }

    return isSameTree(p->left, q->left) &&
           isSameTree(p->right, q->right);
}

int main() {
    struct TreeNode p2 = {2, NULL, NULL};
    struct TreeNode p3 = {3, NULL, NULL};
    struct TreeNode p1 = {1, &p2, &p3};

    struct TreeNode q2 = {2, NULL, NULL};
    struct TreeNode q3 = {3, NULL, NULL};
    struct TreeNode q1 = {1, &q2, &q3};

    if (isSameTree(&p1, &q1)) {
        printf("true\n");
    } else {
        printf("false\n");
    }

    return 0;
}
