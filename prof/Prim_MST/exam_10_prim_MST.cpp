#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>

#define TRUE 1
#define FALSE 0
#define MAX_VERTICES 100
#define INF 1000L

using namespace std;

typedef struct GraphType{
    int n;
    int weight[MAX_VERTICES][MAX_VERTICES];
}GraphType;

int prev_[MAX_VERTICES];
int selected[MAX_VERTICES];
int distance_[MAX_VERTICES];
int visited[MAX_VERTICES];

// 최소 dist[v] 값을 갖는 정점을 반환
int get_min_vertex(int n){
    int v, i;
    for(i = 0; i < n; i++){
        if(!selected[i]){
            v = i;
            break;
        }
    }
    for(i = 0; i < n; i++){
        if(!selected[i] && (distance_[i] < distance_[v])) v = i;
    }
    return v;
}

void prim(GraphType*g, int s, GraphType *p){
    int i, u, v;
    //int prev_ = 0;
    for(u = 0; u < g->n; u++){
        distance_[u] = INF;
        prev_[u] = -1;
        selected[u] = FALSE;
    }
    distance_[s] = 0;
    for(i = 0; i < g->n; i++){
        u = get_min_vertex(g->n);

        if(distance_[u] == INF) return;

        selected[u] = TRUE;
        
        //if(u == s)p->weight[s][s] = 0;
        if(prev_[u] != -1){
            p->weight[prev_[u]][u] = distance_[u];
            p->weight[u][prev_[u]] = distance_[u];
        }

        printf("정점 %d 추가\n", u);

        for(v = 0; v < g->n; v++){
            if(g->weight[u][v] != INF){
                if(!selected[v] && g->weight[u][v] < distance_[v]){
                    distance_[v] = g->weight[u][v];

                    if(prev_[v] >= 0){
                        // -1이 아니라면? distance에 저장된 결과가 있다는 의미임.
                        p->weight[prev_[v]][v] = INF;
                        p->weight[v][prev_[v]] = INF;
                    }

                    prev_[v] = u;
                }
            }
        }
    }
}

void preorder(GraphType*g, int cur){

    visited[cur] = TRUE;

    cout << cur << "->";

    for(int i = 0; i < 7; i++){
        if(g->weight[cur][i] < INF && !visited[i]){
            preorder(g, i);
        }
    }
}

int main(){
    GraphType g = {
        7,
        {{0,29,INF,INF,INF,10,INF},
        {29, 0, 16,INF, INF, INF, 15},
        {INF, 16, 0, 12, INF, INF, INF},
        {INF, INF, 12, 0, 22, INF, 18},
        {INF, INF, INF, 22, 0, 27, 25},
        {10, INF, INF, INF, 27, 0, INF},
        {INF, 15, INF, 18, 25, INF, 0}}
    };

     GraphType p = {
        7,
        {{0,29,INF,INF,INF,10,INF},
        {29, 0, 16,INF, INF, INF, 15},
        {INF, 16, 0, 12, INF, INF, INF},
        {INF, INF, 12, 0, 22, INF, 18},
        {INF, INF, INF, 22, 0, 27, 25},
        {10, INF, INF, INF, 27, 0, INF},
        {INF, 15, INF, 18, 25, INF, 0}}
    };

    for(int i = 0; i < 7; i++){
        for(int j = 0; j < 7; j++){
            p.weight[i][j] = INF;
        }
    }

    prim(&g, 0, &p);

    for(int i = 0; i < 7; i++){
        for(int j = 0; j < 7; j++){
            cout << p.weight[i][j] << " ";
        }
        cout << endl;
    }

    for(int i = 0; i < 7; i++){
        visited[i] = FALSE;
    }

    preorder(&p, 0);
    cout << endl;

    return 0;
}
