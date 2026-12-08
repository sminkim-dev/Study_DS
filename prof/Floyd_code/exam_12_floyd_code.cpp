
#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 100
#define INF 1000L

typedef struct GraphType{
    int n;
    int weight[MAX_VERTICES][MAX_VERTICES];
}GraphType;

void printA(int A[][7], GraphType *g){
    for(int i = 0; i < g->n; i++){
        for(int j = 0; j < g->n; j++){
            if(A[i][j] < INF) printf(" %3d", A[i][j]);
            else printf("   *");
        }
        printf("\n");
    }
    printf("\n-------------------------------------\n");
}

void floyd(GraphType* g)
{
    int A[7][7];
    int i, j, k;

    for (i = 0; i < g->n; i++)
        for (j = 0; j < g->n; j++)
            A[i][j] = g->weight[i][j];

    //printA(A, g);

    for (k = 0; k < g->n; k++) {
        for (i = 0; i < g->n; i++)
            for (j = 0; j < g->n; j++)
                if(A[i][k] != INF && A[k][j] != INF)
                if (A[i][k] + A[k][j] < A[i][j])
                    A[i][j] = A[i][k] + A[k][j];

        //printA(A, g);
    }

    for(int i = 0; i < g->n; i++){
        for(int j = 0; j < g->n; j++){
            if(A[i][j] < INF) printf(" %3d", A[i][j]);
            else printf("   *");
        }
        printf("\n");
    }
    printf("\n-------------------------------------\n");

    for(int i = 0; i < g->n; i++){
        for(int j = 0; j < g->n; j++){
            if(A[i][j] < INF) printf(" %3d", A[i][j]);
            else printf("   *");
        }
        printf("\n");
    }
    printf("\n-------------------------------------\n");
    for(int i = 0; i < g->n; i++){
        for(int j = 0; j < g->n; j++){
            if(A[i][j] < INF) printf(" %3d", A[i][j]);
            else printf("   *");
        }
        printf("\n");
    }
    printf("\n-------------------------------------\n");
}

int main(void)
{
    GraphType g = { 7,
    {{ 0,  -7,  INF, INF,   3,  10, INF },
    { -7,  0,    4,  10,   2,   6, INF },
    { INF,  4,    0,   2, INF, INF, INF },
    { INF, 10,    2,   0,  11,   9,   4 },
    { 3,  2,  INF,  11,   0, INF,   5 },
    { 10,  6,  INF,   9, INF,   0, INF },
    { INF, INF, INF,   4,   5, INF,   0 } }
    };

    floyd(&g);

    return 0;
}
