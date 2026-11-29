#include <stdio.h>
#include <stdlib.h>

// 인접 배열로 표현된 그래프에 대한 깊이 우선탐색 프로그램 구현
#define MAX_VERTICES 50
#define TRUE 1
#define FALSE 0

typedef struct GraphNode
{
	int vertex;
	struct GraphNode *link;
} GraphNode;

typedef struct GraphType
{
	int n;
	struct GraphNode *adj_list[MAX_VERTICES];
} GraphType;

void init(GraphType *g)
{
	int r;
	g->n = 0;
	for (r = 0; r < MAX_VERTICES; r++)
	{
		g->adj_list[r] = 0;
	}
}

void insert_vertex(GraphType *g)
{
	if (((g->n) + 1) > MAX_VERTICES)
	{
		fprintf(stderr, "그래프 : 정점 개수 초과.\n");
		return;
	}
	g->n++;
}

void insert_edge(GraphType *g, int u, int v)
{
	GraphNode *node;
	if (u < 0 || v < 0 || u >= g->n || v >= g->n)
	{
		fprintf(stderr, "그래프 : 정점 번호 오류\n");
		return;
	}
	node = (GraphNode *)malloc(sizeof(GraphNode));
	node->vertex = v;
	node->link = g->adj_list[u];
	g->adj_list[u] = node;
}

void print_adj_list(GraphType *g)
{
	for (int i = 0; i < g->n; i++)
	{
		GraphNode *node = g->adj_list[i];
		printf("%d의 인접리스트 -> ", i);
		while (node != NULL)
		{
			printf("%d ", node->vertex);
			node = node->link;
		}
		printf("\n");
	}
}

int visited[MAX_VERTICES];

void dfs_list(GraphType *g, int v)
{
	GraphNode *w;
	visited[v] = TRUE;		  // 정점 v의 방문 표시
	printf("정점 %d -> ", v); // 방문한 정점 표시
	for (w = g->adj_list[v]; w; w = w->link)
	{ // 인접 정점 탐색
		if (!visited[w->vertex])
		{
			dfs_list(g, w->vertex); // 정점 w에서 dfs 새로 시작
		}
	}
}

int main()
{
	GraphType *g;
	g = (GraphType *)malloc(sizeof(GraphType));
	init(g);

	for (int i = 0; i < 4; i++)
	{
		insert_vertex(g);
	}

	insert_edge(g, 0, 1);
	insert_edge(g, 1, 0);
	insert_edge(g, 0, 2);
	insert_edge(g, 2, 0);
	insert_edge(g, 0, 3);
	insert_edge(g, 3, 0);
	insert_edge(g, 1, 2);
	insert_edge(g, 2, 1);
	insert_edge(g, 2, 3);
	insert_edge(g, 3, 2);

	// print_adj_list(g);
	for (int i = 0; i < g->n; i++)
	{
		if (!visited[i])
			dfs_list(g, i);
	}

	for (int i = 0; i < g->n; i++)
	{
		GraphNode *node = g->adj_list[i];

		while (node != NULL)
		{
			GraphNode *next = node->link;
			free(node);
			node = next;
		}
	}

	free(g);

	return 0;
}