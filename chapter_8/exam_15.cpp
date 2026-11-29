#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode{
    int data;
    struct TreeNode *left, *right;
}TreeNode;

void print_little_node(TreeNode *node, int key){
    if(node != NULL){
        print_little_node(node->left, key);
        if(node->data == key || node->data > key) return;
        printf("%d보다 작은 노드 : %d\n", key, node->data);
        print_little_node(node->right, key);
    }
}

TreeNode n1 = {25, NULL, NULL};
TreeNode n2 = {20, NULL, &n1};
TreeNode n3 = {40, NULL, NULL};
TreeNode n4 = {30, &n2, &n3};

TreeNode n5 = {55, NULL, NULL};
TreeNode n6 = {60, &n5, NULL};
TreeNode n7 = {80, NULL, NULL};
TreeNode n8 = {70, &n6, &n7};

TreeNode n9 = {50, &n4, &n8};

TreeNode *root = &n9;

int main(){
    int key;
    printf("값을 입력하시오 >> ");
    scanf("%d", &key);
    print_little_node(root , key);

    return 0;
}