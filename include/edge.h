#ifndef EDGE_H
#define EDGE_H

typedef struct {
    int src;     // 시작 정점
    int dest;    // 끝 정점
    int weight;  // 가중치
} Edge;

// 간선 생성
Edge create_edge(int src, int dest, int weight);

// 간선 비교 함수 (qsort용)
int compare_edges(const void* a, const void* b);

// 간선 출력
void print_edge(const Edge* edge);

#endif // EDGE_H