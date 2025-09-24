#ifndef GRAPH_H
#define GRAPH_H

#include "edge.h"

typedef struct {
    int vertices;     // 정점 개수
    int edges;        // 간선 개수
    Edge* edge_list;  // 간선 배열
    int edge_count;   // 현재 추가된 간선 개수
} Graph;

// 그래프 생성
Graph* create_graph(int vertices, int edges);

// 간선 추가
void add_edge(Graph* graph, int src, int dest, int weight);

// 간선들을 가중치 기준으로 정렬
void sort_edges(Graph* graph);

// 그래프 출력
void print_graph(const Graph* graph);

// 그래프 메모리 해제
void free_graph(Graph* graph);

#endif // GRAPH_H