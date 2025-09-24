#include <stdio.h>
#include <stdlib.h>
#include "../include/union_find.h"

UnionFind* create_union_find(int size) {
    UnionFind* uf = (UnionFind*)malloc(sizeof(UnionFind));
    if (!uf) {
        printf("Error: Memory allocation failed for UnionFind\n");
        return NULL;
    }

    uf->size = size;
    uf->parent = (int*)malloc(size * sizeof(int));
    uf->rank = (int*)malloc(size * sizeof(int));

    if (!uf->parent || !uf->rank) {
        printf("Error: Memory allocation failed for UnionFind arrays\n");
        free(uf->parent);
        free(uf->rank);
        free(uf);
        return NULL;
    }

    // 초기화: 각 원소가 자신만의 집합을 형성
    for (int i = 0; i < size; i++) {
        uf->parent[i] = i;
        uf->rank[i] = 0;
    }

    return uf;
}

int find(UnionFind* uf, int x) {
    if (x < 0 || x >= uf->size) {
        printf("Error: Index %d out of bounds\n", x);
        return -1;
    }

    // 경로 압축 (Path Compression)
    if (uf->parent[x] != x) {
        uf->parent[x] = find(uf, uf->parent[x]);
    }

    return uf->parent[x];
}

bool union_sets(UnionFind* uf, int x, int y) {
    int root_x = find(uf, x);
    int root_y = find(uf, y);

    if (root_x == -1 || root_y == -1) {
        return false;
    }

    // 이미 같은 집합에 속함
    if (root_x == root_y) {
        return false;
    }

    // Union by Rank: 작은 랭크의 트리를 큰 랭크의 트리 아래에 붙임
    if (uf->rank[root_x] < uf->rank[root_y]) {
        uf->parent[root_x] = root_y;
    } else if (uf->rank[root_x] > uf->rank[root_y]) {
        uf->parent[root_y] = root_x;
    } else {
        uf->parent[root_y] = root_x;
        uf->rank[root_x]++;
    }

    return true;
}

bool is_connected(UnionFind* uf, int x, int y) {
    return find(uf, x) == find(uf, y);
}

void free_union_find(UnionFind* uf) {
    if (uf) {
        free(uf->parent);
        free(uf->rank);
        free(uf);
    }
}