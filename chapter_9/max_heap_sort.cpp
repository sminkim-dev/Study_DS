#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int key;
} element;
typedef struct{
    element heap[200];
    int heap_size;
} HeapType;

HeapType* create(){
    return (HeapType*)malloc(sizeof(HeapType));
}
void init(HeapType *h){
    h->heap_size = 0;
}
void insert_max_heap(HeapType *h, element item){
    int i;
    i = ++(h->heap_size);

    while((i != 1) && (item.key > h->heap[i/2].key)){
        h->heap[i] = h->heap[i/2];
        i/=2;
    }
    h->heap[i] = item;
}

void insert_min_heap(HeapType *h, element item){
    int i;
    i = ++(h->heap_size);

    while((i != 1) && item.key < h->heap[i / 2].key){
        h->heap[i] = h->heap[i/2];
        i/=2;
    }
    h->heap[i] = item;
}

element delete_max_heap(HeapType *h){
    int parent , child;
    element item, temp;

    item = h->heap[1];
    temp = h->heap[(h->heap_size)--];
    parent = 1;
    child = 2;

    // 힙 사이즈 안, 자식일 경우에 반복문 동작
    while(child <= h->heap_size){
        // child < h->heap_size 조건문은 오른쪽 자식이 있는지 확인하는 조건. heap_size = 4라면 오른쪽 자식이 있고, 반대로 3이라면 오른쪽 자식이 없다는 의미.
        // 뒤에 조건문은 왼쪽 오른쪽 자식 중 큰 자식의 인덱스를 찾는 조건문으로. 오른쪽이 크다면 +1 을 하여 child 인덱스를 한칸 올린다.
        if((child < h->heap_size) && (h->heap[child].key < h->heap[child + 1].key)){
            child++;
        }
        if(temp.key >= h->heap[child].key) break; // 종료 조건으로 위의 child 인덱스를 기준 삼아. 자식 노드보다 클 경우 반복문 종료 / 아니라면 아래로 반복문 진행
        h->heap[parent] = h->heap[child]; // 자식을 부모로 올리는 작업.
        parent = child; // 인덱스도 당연히 자식에서 부모위치로 올려야 함.
        child *= 2; // 이동한 노드에서 자식의 인덱스는 현재 인덱스의 2배이다. 오른쪽은 *2 + 1 허나, 반복문 초반 조건에서 왼쪽 오른쪽을 판별하므로 *2만 한다.
    }// 반복문에서 나간다면 temp의 위치가 정해진 것. 즉슨 루트에서 대소 관게를 비교하며 내려오거나 자리를 잡은 것.
    // 따라서, 해당 parent 인덱스에 temp (마지막 값)을 저장한다. return item은 루트 (최대값)을 반환하는 코드이기 때문.
    // parent 인덱스를 쓰는 이유는 child 값을 parent에 넣으면서 위치를 옮겨갔기 때문
    // child 초기 값 2, 2에서 왼쪽 오른쪽 값 중 큰 값으로 이동한 뒤에 또 자식이 있다면 내려가는 방식을 반복하는 구조이고, temp가 자식보다 크다는 조건이 성립한다면 알맞은 위치에 도달했다는 증거.
    h->heap[parent] = temp;
    return item;
}

element delete_min_heap(HeapType *h){
    int parent, child;
    element item, temp;

    item = h->heap[1];
    temp = h->heap[(h->heap_size)--];
    parent = 1;
    child = 2;

    while(child <= h->heap_size){
        if((child < h->heap_size) && (h->heap[child].key > h->heap[child + 1].key)){
            child++;
        }
        if(temp.key < h->heap[child].key) break;
        h->heap[parent] = h->heap[child];
        parent = child;
        child *= 2;
    }
    h->heap[parent] = temp;
    return item;
}

void heap_sort(element a[], int n){
    int i;
    HeapType *h;

    h = create();
    init(h);
    for(i = 0; i < n; i++){
        //insert_max_heap(h, a[i]);
        insert_min_heap(h, a[i]);
    }
    for(i = (n - 1); i >= 0; i--){
        // 정렬 원리. delete_max_heap() 함수는 최대값 즉, 루트를 반환하는 함수이기 때문.
        // 오름 차순 정렬
        //a[i] = delete_max_heap(h);
        // 내림 차순 정렬
        a[i] = delete_min_heap(h);
    }
    free(h);
}

#define SIZE 8
int main(){
    element list[SIZE] = {23, 56, 11, 9, 56, 99, 27, 34};
    heap_sort(list, SIZE);
    for(int i = 0; i < SIZE; i++){
        printf("[%d] ", list[i].key);
    }
    printf("\n");

    return 0;
}