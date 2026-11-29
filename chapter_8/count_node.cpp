#include <stdio.h>
#include <stdlib.h>
#include <stack>

using namespace std;

typedef struct TreeNode{
    int data;
    struct TreeNode *left, *right;
} TreeNode;

stack<int> tree_node_1;
stack<int> tree_node_2;

int get_node_count(TreeNode *root){
    int count = 0;

    if(root != NULL){
        count = 1 + get_node_count(root->left) + get_node_count(root->right);
    }
    return count;
}

int get_leaf_count(TreeNode *node){
    int count = 0;

    if(node != NULL){
        if(node->left == NULL && node->right == NULL){
            return 1;
        }
        else count = get_leaf_count(node->left) + get_leaf_count(node->right);
    }
    return count;
}

int get_non_leaf_count(TreeNode *node){
    int count = 0;

    if(node != NULL){
        if(node->left != NULL || node->right != NULL){
            count = 1 + get_non_leaf_count(node->left) + get_non_leaf_count(node->right);
        }
    }
    return count;
}

int max(int a , int b){
    return (a > b) ? a : b;
}

int get_height(TreeNode *node){
    int height = 0;

    if(node != NULL){
        return 1 + max(get_height(node->left), get_height(node->right));
    }
    return height;
}

void inorder_1(TreeNode *root){
    if(root == NULL) return;
    inorder_1(root->left);
    tree_node_1.push(root->data);
    inorder_1(root->right);
}

void inorder_2(TreeNode *root){
    if(root == NULL) return;
    inorder_2(root->left);
    tree_node_2.push(root->data);
    inorder_2(root->right);
}

bool equal(TreeNode *t1, TreeNode *t2){
    inorder_1(t1);
    inorder_2(t2);
    
    if(tree_node_1.size() != tree_node_2.size()) return false;
    else{
        for(int i = 0; i < tree_node_1.size(); i++){
            if(tree_node_1.top() != tree_node_2.top()) return false;
            tree_node_1.pop();
            tree_node_2.pop();
        }
        return true;
    }
}

TreeNode n1 = {1, NULL, NULL};
TreeNode n2 = {4, NULL, NULL};
TreeNode n3 = {'*', &n1, &n2};
TreeNode n4 = {16, NULL, NULL};
TreeNode n5 = {25, NULL, NULL};
TreeNode n6 = {'+', &n4, &n5};
TreeNode n7 = {'+', &n3, &n6};
TreeNode *exp_ = &n7;

TreeNode m1 = {1, NULL, NULL};
TreeNode m2 = {4, NULL, NULL};
TreeNode m3 = {'*', &m1, &m2};
TreeNode m4 = {16, NULL, NULL};
TreeNode m5 = {24, NULL, NULL};
TreeNode m6 = {'+', &m4, &m5};
TreeNode m7 = {'+', &m3, &m6};
TreeNode *exp_2 = &m7;

int main(){
    printf("해당 트리 구조의 총 노드 수는 %d 개입니다.\n", get_node_count(exp_));

    printf("해당 트리 구조의 단말 노드의 수는 %d 개입니다.\n", get_leaf_count(exp_));

    printf("해당 트리 구조의 비단말 노드의 수는 %d 개입니다.\n", get_non_leaf_count(exp_));

    printf("해당 트리의 높이는 %d 입니다.\n", get_height(exp_));

    printf("트리 구조 비교 연산...>Tree_1 과 Tree_2는 ");
    printf((equal(exp_, exp_2) ? "같은 데이터를 가지고 있습니다." : "서로 다른 데이터를 가지고 있습니다."));

    return 0;
}