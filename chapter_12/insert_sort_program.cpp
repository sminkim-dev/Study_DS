#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SWAP(x,y,t) ((t)=(x), (x)=(y), (y)=(t))
#define MAX_SIZE 10

void insert_sort(int list[], int n){
    int i, j, key;
    for(i = 0; i < n; i++){
        key = list[i];
        for(j = i - 1; j >= 0 && list[j]>key; j--){
            list[j + 1] = list[j]; // 레코드의 오른쪽으로 이동
        }
        list[j+1] = key;
    }
}

int main(){
    srand(time(NULL));
    
    int i, n;
    int list[MAX_SIZE];
    n = MAX_SIZE;
    for(i = 0; i < n; i++){
        list[i] = rand() % 100;
    }

    insert_sort(list, n);
    for(int i = 0; i < n; i++){
        printf("%d ", list[i]);
    }
    printf("\n");

    return 0;
}