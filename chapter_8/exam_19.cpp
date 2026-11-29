#include <stdio.h>
#include <stdlib.h>

int arr [11] = {11,3,4,1,56,5,6,2,98,32,23};

typedef struct TreeNode{
    int data;
    struct TreeNode *left, *right;
} TreeNode;

TreeNode * new_node(int data){
    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
    
    if(node == NULL){
        printf("ERROR : 메모리 할당 오류\n");
        exit(0);
    }
    
    node->data = data;
    node->left = NULL;
    node->right = NULL;

    return node;
}

TreeNode* insert(TreeNode *node, int value){
    if(node == NULL) return new_node(value);
    if(value < node->data){
        node->left = insert(node->left, value);
    }
    else if(value > node->data){
        node->right = insert(node->right, value);
    }
    // 중복 방지
    return node; 
}

void inorder(TreeNode *node){
    if(node == NULL)return;
    inorder(node->left);
    printf("[%d] ", node->data);
    inorder(node->right);
}

void descending(TreeNode *node){
    if(node == NULL)return;
    descending(node->right);
    printf("[%d] ", node->data);
    descending(node->left);
}

void descending1(TreeNode *node){
    if(node == NULL)return;
    descending1(node->right);
    node->data += 1;
    printf("[%d] ", node->data);
    descending1(node->left);
}

void setting_free(TreeNode *node){
    if(node == NULL)return;
    setting_free(node->left);
    setting_free(node->right);
    free(node);
}

int main(){

    TreeNode *root = NULL;
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("BST 트리 재구성\n");
    printf("기존 배열 값 : ");
    for(int i = 0; i < size; i++)printf("[%d] ", arr[i]);
    printf("\n");

    printf("processing... >> insert -> inorder\n");
    for(int i = 0; i < size; i++){
        root = insert(root, arr[i]);
    }
    printf("Sorting : ");
    //inorder(root);
    descending(root);

    printf("\n");
    descending1(root);
    printf("\n");
    setting_free(root);
    return 0;
}