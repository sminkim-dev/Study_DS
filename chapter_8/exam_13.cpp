#include <stdio.h>
#include <stdlib.h>

using namespace std;

typedef struct TreeNode{
    int data;
    struct TreeNode *left, *right;
} TreeNode;

int get_height(TreeNode *node){
    if(node == NULL)return 0;

    int left_height = 1 + get_height(node->left);
    int right_height = 1 + get_height(node->right);

    return ((left_height > right_height) ? left_height : right_height);
}

bool isBalanced(TreeNode *node){
    if(node == NULL) return true; // 빈 트리는 균형으로 처리.

    int left_height = get_height(node->left);
    int right_height = get_height(node->right);

    // 확인용
    printf("left_height = %d\tright_height = %d\n", left_height, right_height);
    printf("sub_value = %d\n", left_height - right_height);

    return (left_height - right_height) > 1 ? false : true;
}

TreeNode n1 = {25, NULL, NULL}; // 단말
TreeNode n2 = {20, NULL, &n1}; // 자식이 하나인 노드
TreeNode n3 = {40, NULL, NULL}; // 단말
TreeNode n4 = {30, &n2, &n3};

TreeNode n5 = {55, NULL, NULL}; // 단말
TreeNode n6 = {60, &n5, NULL}; // 자식이 하나인 노드
TreeNode n7 = {80, NULL, NULL}; // 단말
TreeNode n8 = {70, &n6, &n7};

TreeNode n9 = {50, &n4, &n8}; // 루트

TreeNode *root = &n9;

TreeNode m1 = {10, NULL, NULL};
TreeNode m2 = {25, NULL, NULL};
TreeNode m3 = {20, &m1, &m2};
TreeNode m4 = {40, NULL, NULL};
TreeNode m5 = {30, &m3, &m4};

TreeNode m6 = {80, NULL, NULL};
TreeNode m7 = {70, NULL, &m6};

TreeNode m8 = {60, &m5, &m7};
TreeNode m9 = {100, NULL, NULL};
TreeNode m10 = {90, &m8, &m9};

TreeNode *root_1 = &m10;

int main(){
    printf("해당 트리가 균형 트리인지 확인하는 코드입니다.\n");
    printf("현재 트리 : root\n");
    printf((isBalanced(root) == true) ? "균형 트리입니다.\n" : "균형 트리가 아닙니다.\n");

    printf("현재 트리 : root_1\n");
    printf((isBalanced(root_1) == true) ? "균형 트리입니다.\n" : "균형 트리가 아닙니다.\n");

    return 0;
}