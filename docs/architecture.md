# 크루스칼 알고리즘 아키텍처 설계

## 1. 개요

크루스칼 알고리즘은 그래프의 최소 신장 트리(Minimum Spanning Tree, MST)를 찾는 그리디 알고리즘입니다. 이 프로젝트는 C언어로 크루스칼 알고리즘을 효율적으로 구현하는 것을 목표로 합니다.

## 2. 시스템 아키텍처

### 2.1 전체 시스템 구조

```
Kruskal-Algorithm/
├── src/
│   ├── graph.h/.c         # 그래프 자료구조
│   ├── edge.h/.c          # 간선 자료구조
│   ├── union_find.h/.c    # Union-Find 자료구조
│   ├── kruskal.h/.c       # 크루스칼 알고리즘 구현
│   └── main.c             # 메인 프로그램
├── include/               # 헤더 파일들
├── tests/                 # 테스트 코드
├── docs/                  # 문서
└── examples/              # 예제 코드
```

### 2.2 핵심 모듈 설계

#### A. Graph 모듈 (graph.h/c)
**책임**: 그래프 표현 및 기본 연산
```c
typedef struct {
    int vertices;     // 정점 개수
    int edges;        // 간선 개수
    Edge* edge_list;  // 간선 배열
} Graph;
```

**주요 기능**:
- 그래프 생성 및 초기화
- 간선 추가
- 메모리 해제
- 그래프 출력

#### B. Edge 모듈 (edge.h/c)
**책임**: 간선 정보 관리 및 정렬
```c
typedef struct {
    int src;     // 시작 정점
    int dest;    // 끝 정점
    int weight;  // 가중치
} Edge;
```

**주요 기능**:
- 간선 생성
- 가중치 기준 정렬 (qsort 활용)
- 간선 비교 함수

#### C. Union-Find 모듈 (union_find.h/c)
**책임**: 사이클 검출을 위한 분리 집합 자료구조
```c
typedef struct {
    int* parent;  // 부모 노드 배열
    int* rank;    // 랭크 배열 (union by rank 최적화)
    int size;     // 집합의 크기
} UnionFind;
```

**주요 기능**:
- 집합 초기화
- Find 연산 (경로 압축 최적화)
- Union 연산 (랭크 기반 최적화)
- 메모리 해제

#### D. Kruskal 모듈 (kruskal.h/c)
**책임**: 크루스칼 알고리즘 구현
```c
typedef struct {
    Edge* mst_edges;  // MST를 구성하는 간선들
    int edge_count;   // MST 간선 개수
    int total_weight; // MST 총 가중치
} MST;
```

**주요 기능**:
- 크루스칼 알고리즘 실행
- MST 결과 반환
- 결과 검증

## 3. 알고리즘 설계

### 3.1 크루스칼 알고리즘 플로우

```
1. 모든 간선을 가중치 순으로 정렬
2. Union-Find 자료구조 초기화 (각 정점을 별도 집합으로)
3. 정렬된 간선을 순회하면서:
   a. 현재 간선의 두 정점이 다른 집합에 속하면:
      - 간선을 MST에 추가
      - 두 집합을 합침
   b. 같은 집합에 속하면 스킵 (사이클 방지)
4. MST 완성 (V-1개 간선)
```

### 3.2 시간 복잡도
- 간선 정렬: O(E log E)
- Union-Find 연산: O(E α(V)) (α는 아커만 함수의 역함수)
- **전체 시간 복잡도: O(E log E)**

### 3.3 공간 복잡도
- 그래프 저장: O(V + E)
- Union-Find: O(V)
- **전체 공간 복잡도: O(V + E)**

## 4. 인터페이스 설계

### 4.1 주요 API
```c
// Graph 관련
Graph* create_graph(int vertices, int edges);
void add_edge(Graph* graph, int src, int dest, int weight);
void free_graph(Graph* graph);

// Union-Find 관련
UnionFind* create_union_find(int size);
int find(UnionFind* uf, int x);
bool union_sets(UnionFind* uf, int x, int y);
void free_union_find(UnionFind* uf);

// Kruskal 알고리즘
MST* kruskal(Graph* graph);
void print_mst(MST* mst);
void free_mst(MST* mst);
```

### 4.2 입출력 형식
**입력**:
```
정점_수 간선_수
시작정점1 끝정점1 가중치1
시작정점2 끝정점2 가중치2
...
```

**출력**:
```
최소 신장 트리:
정점1 - 정점2: 가중치
...
총 가중치: XXX
```

## 5. 최적화 전략

### 5.1 Union-Find 최적화
- **경로 압축 (Path Compression)**: Find 연산 시 루트까지의 모든 노드가 직접 루트를 가리키도록 함
- **랭크 기반 합집합 (Union by Rank)**: 작은 트리를 큰 트리 아래에 붙여 깊이 최소화

### 5.2 메모리 최적화
- 동적 메모리 할당으로 필요한 만큼만 사용
- 적절한 메모리 해제로 메모리 누수 방지

### 5.3 입출력 최적화
- 파일 입력 지원
- 대용량 그래프 처리를 위한 버퍼링

## 6. 확장 계획

### 6.1 기능 확장
- 프림 알고리즘과의 성능 비교
- 그래프 시각화 (Graphviz 연동)
- 다양한 입력 형식 지원 (JSON, XML 등)

### 6.2 성능 분석
- 벤치마크 테스트 스위트
- 메모리 프로파일링
- 다양한 그래프 유형별 성능 분석

## 7. 개발 가이드라인

### 7.1 코딩 표준
- C99 표준 준수
- 일관된 네이밍 컨벤션 (snake_case)
- 적절한 주석과 문서화

### 7.2 테스트 전략
- 단위 테스트: 각 모듈별 테스트
- 통합 테스트: 알고리즘 전체 동작 테스트
- 성능 테스트: 대용량 그래프 처리 능력

### 7.3 빌드 시스템
- Makefile을 통한 빌드 자동화
- 디버그/릴리스 모드 지원
- 크로스 플랫폼 지원 (Linux, Windows, macOS)