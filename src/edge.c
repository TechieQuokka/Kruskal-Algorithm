#include <stdio.h>
#include "../include/edge.h"

Edge create_edge(int src, int dest, int weight) {
    Edge edge;
    edge.src = src;
    edge.dest = dest;
    edge.weight = weight;
    return edge;
}

int compare_edges(const void* a, const void* b) {
    const Edge* edge_a = (const Edge*)a;
    const Edge* edge_b = (const Edge*)b;

    return edge_a->weight - edge_b->weight;
}

void print_edge(const Edge* edge) {
    printf("(%d) -- %d -- (%d)\n", edge->src, edge->weight, edge->dest);
}