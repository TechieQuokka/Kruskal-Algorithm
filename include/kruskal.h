#ifndef KRUSKAL_H
#define KRUSKAL_H

#include <stdbool.h>
#include "graph.h"
#include "edge.h"

typedef struct {
    Edge* mst_edges;  // MST를 구성하는 간선들
    int edge_count;   // MST 간선 개수
    int total_weight; // MST 총 가중치
    int vertices;     // 정점 개수
} MST;

// 크루스칼 알고리즘 실행
MST* kruskal(Graph* graph);

// MST 결과 출력
void print_mst(const MST* mst);

// MST 결과 검증
bool validate_mst(const MST* mst, int expected_vertices);

// MST 메모리 해제
void free_mst(MST* mst);

#endif // KRUSKAL_H