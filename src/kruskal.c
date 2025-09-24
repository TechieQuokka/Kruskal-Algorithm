#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../include/kruskal.h"
#include "../include/union_find.h"

MST* kruskal(Graph* graph) {
    if (!graph || !graph->edge_list || graph->edge_count == 0) {
        printf("Error: Invalid graph for Kruskal algorithm\n");
        return NULL;
    }

    // MST 구조체 생성
    MST* mst = (MST*)malloc(sizeof(MST));
    if (!mst) {
        printf("Error: Memory allocation failed for MST\n");
        return NULL;
    }

    // MST 초기화
    mst->vertices = graph->vertices;
    mst->edge_count = 0;
    mst->total_weight = 0;

    // MST는 최대 V-1개의 간선을 가짐
    int max_mst_edges = graph->vertices - 1;
    mst->mst_edges = (Edge*)malloc(max_mst_edges * sizeof(Edge));
    if (!mst->mst_edges) {
        printf("Error: Memory allocation failed for MST edges\n");
        free(mst);
        return NULL;
    }

    // 간선들을 가중치 기준으로 정렬
    sort_edges(graph);

    // Union-Find 자료구조 생성
    UnionFind* uf = create_union_find(graph->vertices);
    if (!uf) {
        printf("Error: Failed to create Union-Find structure\n");
        free(mst->mst_edges);
        free(mst);
        return NULL;
    }

    printf("\n=== Kruskal Algorithm Execution ===\n");
    printf("Processing edges in order of weight:\n");

    // 크루스칼 알고리즘 메인 루프
    for (int i = 0; i < graph->edge_count && mst->edge_count < max_mst_edges; i++) {
        Edge current_edge = graph->edge_list[i];

        printf("Considering edge: (%d) -- %d -- (%d) ... ",
               current_edge.src, current_edge.weight, current_edge.dest);

        // 사이클을 형성하지 않는지 확인
        if (!is_connected(uf, current_edge.src, current_edge.dest)) {
            // 간선을 MST에 추가
            mst->mst_edges[mst->edge_count] = current_edge;
            mst->edge_count++;
            mst->total_weight += current_edge.weight;

            // 두 정점을 연결
            union_sets(uf, current_edge.src, current_edge.dest);

            printf("ACCEPTED (MST edge %d)\n", mst->edge_count);
        } else {
            printf("REJECTED (forms cycle)\n");
        }
    }

    free_union_find(uf);

    // MST 완성 여부 확인
    if (mst->edge_count != max_mst_edges) {
        printf("Warning: MST is incomplete. Expected %d edges, got %d\n",
               max_mst_edges, mst->edge_count);
    }

    printf("\n=== Kruskal Algorithm Complete ===\n");
    return mst;
}

void print_mst(const MST* mst) {
    if (!mst) {
        printf("MST is NULL\n");
        return;
    }

    printf("\n=== Minimum Spanning Tree ===\n");
    printf("Vertices: %d\n", mst->vertices);
    printf("Edges: %d\n", mst->edge_count);
    printf("Total Weight: %d\n\n", mst->total_weight);

    if (mst->edge_count > 0) {
        printf("MST Edges:\n");
        for (int i = 0; i < mst->edge_count; i++) {
            printf("  %d. ", i + 1);
            print_edge(&mst->mst_edges[i]);
        }
    }
    printf("\n");
}

bool validate_mst(const MST* mst, int expected_vertices) {
    if (!mst) {
        printf("Validation failed: MST is NULL\n");
        return false;
    }

    if (mst->vertices != expected_vertices) {
        printf("Validation failed: Expected %d vertices, got %d\n",
               expected_vertices, mst->vertices);
        return false;
    }

    int expected_edges = expected_vertices - 1;
    if (mst->edge_count != expected_edges) {
        printf("Validation failed: Expected %d edges, got %d\n",
               expected_edges, mst->edge_count);
        return false;
    }

    printf("MST validation: PASSED\n");
    return true;
}

void free_mst(MST* mst) {
    if (mst) {
        free(mst->mst_edges);
        free(mst);
    }
}