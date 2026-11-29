#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 200
typedef struct{
    int key;
} element;

typedef struct HeapType{
    element heap[MAX_SIZE];
    int heap_size;
} HeapType;
// 현재 요소의 개수가 heap_size인 heap h에 item을 삽입한다.
void insert_max_heap(HeapType *h, element item){
    int i;
    i = ++(h->heap_size);

    // 트리를 거슬러 올라가면서 부모 노드와 비교하는 과정 
    while((i != 1) && (item.key > h->heap[i / 2].key)){
        // 자식 노드의 / 2는 부모 노드의 인덱스 이기 때문
        h->heap[i] = h->heap[i/2];
        i/=2;
    }
    h->heap[i] = item; // 새로운 노드르르 삽임 
}

void print_max_heap(HeapType *h){
    for(int i = 0; i < h->heap_size; i++){
        printf("[%d] ", h->heap[i].key);
    }
    printf("\n");
}

int main(){
    HeapType h = {};
    for(int i = 0; i < 20; i++){
        element value = {i};
        insert_max_heap(&h, value);
    }
    print_max_heap(&h);

    return 0;
}