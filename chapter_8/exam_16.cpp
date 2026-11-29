#include <stdio.h>
#include <stdlib.h>

using namespace std;

typedef struct TreeNode{
    int data;
    struct TreeNode *left, *right;
} TreeNode;

int get_one_child_node(TreeNode *node, int &count){
    if(node == NULL)return 0;
    get_one_child_node(node->left, count);
    if((node->left == NULL && node->right != NULL) || (node->left != NULL && node->right == NULL)){
        // child가 하나인 노드
        count+=1;
    }
    get_one_child_node(node->right, count);

    return count;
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

    int count = 0;
    printf("자식이 하나인 노드의 개수는 : %d\n", get_one_child_node(root, count));

    return 0;
}