#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/graph.h"
#include "../include/kruskal.h"

void print_usage(const char* program_name) {
    printf("Usage: %s [input_file]\n", program_name);
    printf("  input_file: Optional input file path\n");
    printf("  If no input file provided, will read from stdin\n");
    printf("\nInput format:\n");
    printf("  Line 1: <vertices> <edges>\n");
    printf("  Next <edges> lines: <src> <dest> <weight>\n");
}

Graph* read_graph_from_file(FILE* file) {
    int vertices, edges;

    if (fscanf(file, "%d %d", &vertices, &edges) != 2) {
        printf("Error: Failed to read graph dimensions\n");
        return NULL;
    }

    if (vertices <= 0 || edges < 0) {
        printf("Error: Invalid graph dimensions (%d vertices, %d edges)\n", vertices, edges);
        return NULL;
    }

    printf("Creating graph with %d vertices and %d edges...\n", vertices, edges);
    Graph* graph = create_graph(vertices, edges);
    if (!graph) {
        return NULL;
    }

    for (int i = 0; i < edges; i++) {
        int src, dest, weight;
        if (fscanf(file, "%d %d %d", &src, &dest, &weight) != 3) {
            printf("Error: Failed to read edge %d\n", i + 1);
            free_graph(graph);
            return NULL;
        }

        add_edge(graph, src, dest, weight);
    }

    return graph;
}

void demonstrate_example() {
    printf("\n=== Demo: Creating sample graph ===\n");

    // 예제 그래프 생성 (6개 정점, 9개 간선)
    Graph* graph = create_graph(6, 9);
    if (!graph) {
        return;
    }

    // 간선 추가
    add_edge(graph, 0, 1, 4);
    add_edge(graph, 0, 2, 3);
    add_edge(graph, 1, 2, 1);
    add_edge(graph, 1, 3, 2);
    add_edge(graph, 2, 3, 4);
    add_edge(graph, 3, 4, 2);
    add_edge(graph, 3, 5, 6);
    add_edge(graph, 4, 5, 3);
    add_edge(graph, 2, 4, 5);

    // 그래프 출력
    print_graph(graph);

    // 크루스칼 알고리즘 실행
    MST* mst = kruskal(graph);
    if (mst) {
        print_mst(mst);
        validate_mst(mst, graph->vertices);
        free_mst(mst);
    }

    free_graph(graph);
}

int main(int argc, char* argv[]) {
    printf("=== Kruskal's Minimum Spanning Tree Algorithm ===\n");

    // 명령행 인수가 없으면 데모 실행
    if (argc == 1) {
        printf("No input file provided. Running demonstration...\n");
        demonstrate_example();
        return 0;
    }

    // 도움말 요청
    if (argc == 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        print_usage(argv[0]);
        return 0;
    }

    // 파일에서 그래프 읽기
    FILE* input_file;
    if (strcmp(argv[1], "-") == 0) {
        input_file = stdin;
        printf("Reading graph from standard input...\n");
    } else {
        input_file = fopen(argv[1], "r");
        if (!input_file) {
            printf("Error: Cannot open file '%s'\n", argv[1]);
            print_usage(argv[0]);
            return 1;
        }
        printf("Reading graph from file: %s\n", argv[1]);
    }

    Graph* graph = read_graph_from_file(input_file);

    if (input_file != stdin) {
        fclose(input_file);
    }

    if (!graph) {
        printf("Failed to create graph from input\n");
        return 1;
    }

    // 그래프 출력
    print_graph(graph);

    // 크루스칼 알고리즘 실행
    MST* mst = kruskal(graph);
    if (mst) {
        print_mst(mst);

        if (validate_mst(mst, graph->vertices)) {
            printf("SUCCESS: Minimum Spanning Tree found!\n");
        } else {
            printf("WARNING: MST may be incomplete or invalid\n");
        }

        free_mst(mst);
    } else {
        printf("Failed to compute Minimum Spanning Tree\n");
    }

    free_graph(graph);
    return 0;
}