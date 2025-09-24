#ifndef UNION_FIND_H
#define UNION_FIND_H

#include <stdbool.h>

typedef struct {
    int* parent;  // 부모 노드 배열
    int* rank;    // 랭크 배열 (union by rank 최적화)
    int size;     // 집합의 크기
} UnionFind;

// Union-Find 자료구조 생성
UnionFind* create_union_find(int size);

// Find 연산 (경로 압축 최적화)
int find(UnionFind* uf, int x);

// Union 연산 (랭크 기반 최적화)
bool union_sets(UnionFind* uf, int x, int y);

// 두 원소가 같은 집합에 속하는지 확인
bool is_connected(UnionFind* uf, int x, int y);

// Union-Find 자료구조 메모리 해제
void free_union_find(UnionFind* uf);

#endif // UNION_FIND_H