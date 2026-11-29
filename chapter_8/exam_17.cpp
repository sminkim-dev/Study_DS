#include <stdio.h>
#include <stdlib.h>

using namespace std;

typedef struct TreeNode{
    int data;
    struct TreeNode *left, *right;
} TreeNode;

void search(TreeNode *node, int &min, int &max){
    if(node == NULL) return;
    search(node->left, min, max);
    if(node->data < min) min = node->data;
    else if(node->data > max) max = node->data;
    search(node->right, min,max);
}

TreeNode k1 = {42, NULL, NULL};
TreeNode k2 = {7, NULL, NULL};
TreeNode k3 = {15, &k1, &k2};

TreeNode k4 = {90, NULL, NULL};
TreeNode k5 = {3, &k4, NULL};

TreeNode k6 = {28, NULL, NULL};
TreeNode k7 = {60, &k5, &k6};

TreeNode k8 = {20, &k3, &k7};

TreeNode *root_2 = &k8;

int main(){
    int min, max;
    min = max = root_2->data;
    search(root_2, min, max);
    printf("해당 트리 노드의 최소값 : %d\t최대값 : %d\n", min, max);

    return 0;
}