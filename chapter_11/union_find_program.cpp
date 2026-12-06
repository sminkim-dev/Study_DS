#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 50

int parnet[MAX_VERTICES];

void set_init(int n){
    for(int i = 0; i < n; i++){
        parnet[i] = -1;
    }
}

// curr 가 속하는 집합을 반환한다.
int set_find(int curr){
    if(parnet[curr] == -1){
        return curr;
    }
    while(parnet[curr] != -1){
        curr = parnet[curr];
    }
    return curr;
}

// 두개의 원소가 속한 집합을 합친다.
void set_union(int a, int b){
    int root1 = set_find(a); // 노드 a의 루트를 찾는다.
    int root2 = set_find(b); // 노드 b의 루트를 찾는다.
    if(root1 != root2){
        parnet[root1] = root2;
    }
}