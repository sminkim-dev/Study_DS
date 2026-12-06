#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10
#define SWAP(x, y, t) ((t)=(x), (x)=(y), (y)=(t))

void bubble_sort(int list[], int n){
    int i, j, temp;
    for(i = n - 1; i > 0; i--){
        for(j = 0; j < i; j++){
            // 앞 뒤의 레코드를 비교한 후 교체
            if(list[j] > list[j+1]){
                SWAP(list[j], list[j+1], temp);
            }
        }
    }
}

int main(){
    srand(time(NULL));

    int n = MAX_SIZE;
    int list[MAX_SIZE];
    for(int i = 0; i < n; i++){
        list[i] = rand()%100;
    }
    bubble_sort(list , n);
    for(int i = 0; i < n; i++){
        printf("%d ", list[i]);
    }
    printf("\n");

    return 0;
}