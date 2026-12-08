
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fstream>
#include <iostream>
#include <string>

#define MAX_ELEMENT 200

using namespace std;

typedef struct TreeNode {
    int weight;
    char ch;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

typedef struct {
    TreeNode* ptree;
    char ch;
    int key;
} element;

typedef struct {
    element heap[MAX_ELEMENT];
    int heap_size;
} HeapType;

char * code_table[256];

// 생성 함수
HeapType* create()
{
    return (HeapType*)malloc(sizeof(HeapType));
}

// 초기화 함수
void init(HeapType* h)
{
    h->heap_size = 0;
}

// 삽입 함수
void insert_min_heap(HeapType* h, element item)
{
    int i;
    i = ++(h->heap_size);

    while ((i != 1) && (item.key < h->heap[i / 2].key)) {
        h->heap[i] = h->heap[i / 2];
        i /= 2;
    }
    h->heap[i] = item;
}

// 삭제 함수
element delete_min_heap(HeapType* h)
{
    int parent, child;
    element item, temp;

    item = h->heap[1];
    temp = h->heap[(h->heap_size)--];

    parent = 1;
    child = 2;

    while (child <= h->heap_size) {
        if ((child < h->heap_size) &&
            (h->heap[child].key > h->heap[child + 1].key))
            child++;

        if (temp.key < h->heap[child].key) break;

        h->heap[parent] = h->heap[child];
        parent = child;
        child *= 2;
    }

    h->heap[parent] = temp;
    return item;
}

// 이진 트리 생성 함수
TreeNode* make_tree(TreeNode* left, TreeNode* right)
{
    TreeNode* node =
        (TreeNode*)malloc(sizeof(TreeNode));

    node->left = left;
    node->right = right;
    return node;
}

// 이진 트리 제거 함수
void destroy_tree(TreeNode* root)
{
    if (root == NULL) return;

    destroy_tree(root->left);
    destroy_tree(root->right);
    free(root);
}

int is_leaf(TreeNode* root)
{
    return !(root->left) && !(root->right);
}

void print_array(int codes[], int n)
{
    for (int i = 0; i < n; i++)
        printf("%d", codes[i]);

    printf("\n");
}

char * array_to_string(int codes[], int n)
{
    char * str = (char *)malloc(sizeof(char) * n + 1);

    for (int i = 0; i < n; i++)
        str[i] = codes[i] + '0';

    str[n] = '\0';
    return str;
}

void print_codes(TreeNode* root, int codes[], int top)
{
    // 1을 저장하고 순환호출한다.
    if (root->left) {
        codes[top] = 1;
        print_codes(root->left, codes, top + 1);
    }

    // 0을 저장하고 순환호출한다.
    if (root->right) {
        codes[top] = 0;
        print_codes(root->right, codes, top + 1);
    }

    // 단말노드이면 코드를 출력한다.
    if (is_leaf(root)) {
        printf("%c: ", root->ch);
        print_array(codes, top);
        //array_to_string(code_table[root->ch], codes, top);
        code_table[root->ch] = array_to_string(codes, top);
    }
}

// 허프만 코드 생성 함수
TreeNode * huffman_tree(int freq[], char ch_list[], int n)
{
    int i;
    TreeNode *node, *x;
    HeapType* heap;
    element e, e1, e2;
    int codes[100];
    int top = 0;

    heap = create();
    init(heap);

    for (i = 0; i < n; i++) {
        node = make_tree(NULL, NULL);
        e.ch = node->ch = ch_list[i];
        e.key = node->weight = freq[i];
        e.ptree = node;
        insert_min_heap(heap, e);
    }

    for (i = 1; i < n; i++) {
        // 최소값을 가지는 두개의 노드를 삭제
        e1 = delete_min_heap(heap);
        e2 = delete_min_heap(heap);

        // 두개의 노드를 합친다.
        x = make_tree(e1.ptree, e2.ptree);
        e.key = x->weight = e1.key + e2.key;
        e.ptree = x;

        printf("%d+%d->%d \n", e1.key, e2.key, e.key);
        insert_min_heap(heap, e);
    }

    e = delete_min_heap(heap); // 최종 트리
    print_codes(e.ptree, codes, top);

    // destroy_tree(e.ptree);
    free(heap);

    return e.ptree;
}

int encode(char input[], int len, char * output)
{
    int offset = 0;

    for (int i = 0; i < len; i++) {
        strcpy(&output[offset], code_table[input[i]]);
        offset += strlen(code_table[input[i]]);
    }

    return offset;
}

int decode(char h_code[], int len, TreeNode * h_tree, char *ret)
{
    int offset = 0;
    TreeNode *cur = h_tree;

    for (int i = 0; i < len; i++) {
        if (h_code[i] == '1') {
            cur = cur->left;
        }
        else {
            cur = cur->right;
        }

        if (cur->left == nullptr && cur->right == nullptr) {
            ret[offset++] = cur->ch;
            cur = h_tree;
        }
    }

    return offset;
}

int main(void)
{
    ifstream in("ds.txt");

    if (in.fail()) {
        cout << "파일을 여는 데 실패했습니다." << endl;
        return 0;
    }

    int freq[128] = {0, };
    char ch_list[128];

    string line;

    while (!in.eof()) {
        getline(in, line); // 또는 in >> line;

        cout << "입력한 문장의 길이:" << line.length() << endl;
        cout << "입력한 문장의 첫번째 문자:" << line[0] << endl;

        for(int i = 0; i < line.length(); i++){
            if(31 < line[i] && line[i] < 127){
                freq[line[i] - 32]++;
            }
        }

        /* 이곳에서 각 문자의 빈도수를 저장할 것*/
        cout << line << endl;
    }

    in.close();
    for(int i = 0; i < 128; i++){
        cout << i << " :" << freq[i] << endl;
        if(31 < i && i < 127){
            ch_list[i - 32] = (char)i;
        }
    }

    TreeNode * tree = huffman_tree(freq, ch_list, 95);

    ifstream in2("ds.txt");
    
    string line2;
    char input[10000];
    char output[100000];
    int idx = 0;

    while (!in2.eof()) {
        getline(in2, line2); // 또는 in >> line;
        for(int i = 0; i < line2.length(); i++){
            if(31 < line2[i] && line2[i] < 127){
                input[idx++] = line2[i];
            }
        }
    }
    int len = encode(input, 500, output);
    cout << output << endl;

    in2.close();

    char ret[10000];
    decode(output, len , tree , ret);
    cout << ret << endl;

    return 0;
}
