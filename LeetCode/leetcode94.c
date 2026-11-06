
#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

void percorrer(struct TreeNode* root, int* vetor, int* tamanho) {
    if (root == NULL) {
        return;
    }

    percorrer(root->left, vetor, tamanho);

    vetor[*tamanho] = root->val;
    (*tamanho)++;

    percorrer(root->right, vetor, tamanho);
}

int* inorderTraversal(struct TreeNode* root, int* returnSize) {
    *returnSize = 0;

    int* vetor = malloc(100 * sizeof(int));

    if (vetor == NULL) {
        return NULL;
    }

    percorrer(root, vetor, returnSize);

    return vetor;
}

int main() {
    struct TreeNode n1 = {1, NULL, NULL};
    struct TreeNode n3 = {3, NULL, NULL};
    struct TreeNode n2 = {2, &n1, &n3};
    struct TreeNode n6 = {6, NULL, NULL};
    struct TreeNode n4 = {4, &n2, &n6};

    int returnSize;

    int* resultado = inorderTraversal(&n4, &returnSize);

    if (resultado == NULL) {
        printf("Erro na alocacao de memoria.\n");
        return 1;
    }

    printf("Percurso Inorder: ");

    for (int i = 0; i < returnSize; i++) {
        printf("%d ", resultado[i]);
    }

    printf("\n");

    free(resultado);

    return 0;
}
