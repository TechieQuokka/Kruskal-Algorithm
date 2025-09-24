#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/graph.h"

Graph* create_graph(int vertices, int edges) {
    if (vertices <= 0 || edges < 0) {
        printf("Error: Invalid graph parameters\n");
        return NULL;
    }

    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (!graph) {
        printf("Error: Memory allocation failed for Graph\n");
        return NULL;
    }

    graph->vertices = vertices;
    graph->edges = edges;
    graph->edge_count = 0;

    if (edges > 0) {
        graph->edge_list = (Edge*)malloc(edges * sizeof(Edge));
        if (!graph->edge_list) {
            printf("Error: Memory allocation failed for edge list\n");
            free(graph);
            return NULL;
        }
    } else {
        graph->edge_list = NULL;
    }

    return graph;
}

void add_edge(Graph* graph, int src, int dest, int weight) {
    if (!graph) {
        printf("Error: Graph is NULL\n");
        return;
    }

    if (graph->edge_count >= graph->edges) {
        printf("Error: Graph is full (max %d edges)\n", graph->edges);
        return;
    }

    if (src < 0 || src >= graph->vertices || dest < 0 || dest >= graph->vertices) {
        printf("Error: Invalid vertex indices (%d, %d)\n", src, dest);
        return;
    }

    graph->edge_list[graph->edge_count] = create_edge(src, dest, weight);
    graph->edge_count++;
}

void sort_edges(Graph* graph) {
    if (!graph || !graph->edge_list) {
        printf("Error: Invalid graph for sorting\n");
        return;
    }

    qsort(graph->edge_list, graph->edge_count, sizeof(Edge), compare_edges);
}

void print_graph(const Graph* graph) {
    if (!graph) {
        printf("Graph is NULL\n");
        return;
    }

    printf("\n=== Graph Information ===\n");
    printf("Vertices: %d\n", graph->vertices);
    printf("Edges: %d/%d\n", graph->edge_count, graph->edges);
    printf("\n=== Edge List ===\n");

    for (int i = 0; i < graph->edge_count; i++) {
        printf("Edge %d: ", i + 1);
        print_edge(&graph->edge_list[i]);
    }
    printf("\n");
}

void free_graph(Graph* graph) {
    if (graph) {
        free(graph->edge_list);
        free(graph);
    }
}