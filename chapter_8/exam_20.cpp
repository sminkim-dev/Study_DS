#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 50

typedef struct element {
    char name[MAX_SIZE];
    char tel_number[MAX_SIZE];
} element;

typedef struct TreeNode {
    element data;
    struct TreeNode *left, *right;
} TreeNode;

TreeNode *new_node(const char *name, const char *tel_number) {
    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));

    if (node == NULL) {
        fprintf(stderr, "메모리 할당 오류\n");
        exit(EXIT_FAILURE);
    }

    // 입력 길이는 main에서 최대 49자로 제한
    strcpy(node->data.name, name);
    strcpy(node->data.tel_number, tel_number);
    node->left = NULL;
    node->right = NULL;

    return node;
}

TreeNode *insert(TreeNode *node,
                 const char *name, const char *tel_number) {
    if (node == NULL) {
        return new_node(name, tel_number);
    }

    int cmp = strcmp(name, node->data.name);

    if (cmp < 0) {
        node->left = insert(node->left, name, tel_number);
    }
    else if (cmp > 0) {
        node->right = insert(node->right, name, tel_number);
    }
    else {
        // 같은 이름이면 전화번호 갱신
        strcpy(node->data.tel_number, tel_number);
    }

    return node;
}

TreeNode *search(TreeNode *node, const char *name) {
    if (node == NULL) return NULL;

    int cmp = strcmp(name, node->data.name);

    if (cmp < 0) {
        return search(node->left, name);
    }
    if (cmp > 0) {
        return search(node->right, name);
    }

    return node;
}

TreeNode *del_node(TreeNode *node, const char *name) {
    if (node == NULL) return NULL;

    int cmp = strcmp(name, node->data.name);

    if (cmp < 0) {
        node->left = del_node(node->left, name);
    }
    else if (cmp > 0) {
        node->right = del_node(node->right, name);
    }
    else {
        // 왼쪽 자식이 없으면 오른쪽 자식으로 대체
        if (node->left == NULL) {
            TreeNode *next = node->right;
            free(node);
            return next;
        }

        // 오른쪽 자식이 없으면 왼쪽 자식으로 대체
        if (node->right == NULL) {
            TreeNode *next = node->left;
            free(node);
            return next;
        }

        // 자식이 둘이면 오른쪽 서브트리의 최솟값으로 대체
        TreeNode *successor = node->right;
        while (successor->left != NULL) {
            successor = successor->left;
        }

        // 구조체 대입으로 이름과 전화번호를 함께 복사
        node->data = successor->data;

        // 복사한 원본 노드 삭제
        node->right = del_node(node->right, node->data.name);
    }

    return node;
}

void free_tree(TreeNode *node) {
    if (node == NULL) return;

    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

int main(void) {
    TreeNode *root = NULL;
    char command;
    char name[MAX_SIZE];
    char tel_number[MAX_SIZE];

    while (1) {
        printf("\n삽입(i), 탐색(s), 삭제(d), 끝내기(q) : ");

        // 앞의 공백이 이전 입력의 줄바꿈을 건너뜀
        if (scanf(" %c", &command) != 1) break;
        if (command == 'q') break;

        switch (command) {
            case 'i': {
                printf("이름 전화번호 : ");
                if (scanf("%49s %49s", name, tel_number) != 2) {
                    goto cleanup;
                }

                root = insert(root, name, tel_number);
                break;
            }

            case 's': {
                printf("찾을 이름 : ");
                if (scanf("%49s", name) != 1) goto cleanup;

                TreeNode *found = search(root, name);

                if (found != NULL) {
                    printf("%s의 전화번호 : %s\n",
                           found->data.name,
                           found->data.tel_number);
                }
                else {
                    printf("등록되지 않은 이름입니다.\n");
                }
                break;
            }

            case 'd': {
                printf("삭제할 이름 : ");
                if (scanf("%49s", name) != 1) goto cleanup;

                if (search(root, name) != NULL) {
                    root = del_node(root, name);
                    printf("삭제했습니다.\n");
                }
                else {
                    printf("등록되지 않은 이름입니다.\n");
                }
                break;
            }

            default:
                printf("잘못된 명령입니다.\n");
        }
    }

cleanup:
    free_tree(root);
    return 0;
}