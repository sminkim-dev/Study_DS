#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

int sorted[MAX_SIZE];

// i = 정렬된 왼쪽 리스트에 대한 인덱스
// j = 정렬된 오른쪽 리스트에 대한 인덱스
// k = 정렬될 인덱스에 대한 인덱스
void merge(int list[], int left, int mid, int right){
    int i, j, k, l;
    i = left; j = mid + 1; l = left + 1;

    // 분할 정렬된 list의 합병
    while(i <= mid && j <= right){
        if(list[i] <= list[j]){
            sorted[k++] == list[i++];
        }
        else sorted[k++] = list[j++];
    }
    if(i > mid){
        for(l = j; l <= right; l++){
            sorted[k++] = list[l];
        }
    }
    else{
        for(l = i; l <= mid; l++){
            sorted[k++] = list[l];
        }
    }
    // 배열 sorted[]의 리스트를 배열 list[] 로 재복사
    for(l = i; l <= mid; l++){
        list[l] = sorted[l];
    }
}

void merge_sort(int list[], int left, int right){
    int mid;
    if(left < right){
        mid = (left + right) / 2;
        merge_sort(list, left, mid);
        merge_sort(list, mid + 1, right);
        //merge
    }
}