# 크루스칼 알고리즘 (Kruskal's Algorithm)

C언어로 구현한 크루스칼 알고리즘을 사용하여 그래프의 최소 신장 트리(Minimum Spanning Tree)를 찾는 프로그램입니다.

## 🌟 특징

- **효율적인 구현**: Union-Find 자료구조와 경로 압축, 랭크 기반 합집합 최적화 적용
- **모듈화된 설계**: Graph, Edge, Union-Find, Kruskal 모듈로 구성
- **메모리 안전성**: 동적 메모리 할당과 적절한 해제
- **다양한 입력 방식**: 파일 입력, 표준 입력, 내장 데모 지원
- **상세한 실행 과정**: 알고리즘 실행 과정을 단계별로 출력

## 📁 프로젝트 구조

```
Kruskal-Algorithm/
├── src/                    # 소스 코드
│   ├── main.c             # 메인 프로그램
│   ├── graph.c            # 그래프 자료구조
│   ├── edge.c             # 간선 자료구조
│   ├── union_find.c       # Union-Find 자료구조
│   └── kruskal.c          # 크루스칼 알고리즘
├── include/               # 헤더 파일
│   ├── graph.h
│   ├── edge.h
│   ├── union_find.h
│   └── kruskal.h
├── examples/              # 예제 입력 파일
│   ├── graph1.txt
│   ├── graph2.txt
│   └── graph3.txt
├── docs/                  # 문서
│   └── architecture.md    # 아키텍처 설계 문서
├── tests/                 # 테스트 코드 (향후 추가)
├── build/                 # 빌드 파일 (생성됨)
├── Makefile              # 빌드 설정
└── README.md             # 프로젝트 설명
```

## 🔧 빌드 및 실행

### 빌드

```bash
make                # 기본 빌드
make debug          # 디버그 빌드
make release        # 릴리스 빌드 (최적화)
```

### 실행

```bash
# 내장 데모 실행
./kruskal

# 파일에서 입력 읽기
./kruskal examples/graph1.txt

# 표준 입력에서 읽기
./kruskal -

# 도움말 보기
./kruskal --help
```

### 기타 명령어

```bash
make clean          # 빌드 파일 정리
make rebuild        # 재빌드
make demo           # 데모 실행
make test           # 예제 파일로 테스트
make help           # 사용 가능한 명령어 보기
```

## 📝 입력 형식

```
<정점_수> <간선_수>
<시작_정점> <끝_정점> <가중치>
<시작_정점> <끝_정점> <가중치>
...
```

### 예제

```
6 9
0 1 4
0 2 3
1 2 1
1 3 2
2 3 4
3 4 2
3 5 6
4 5 3
2 4 5
```

## 📊 알고리즘 복잡도

- **시간 복잡도**: O(E log E)
  - 간선 정렬: O(E log E)
  - Union-Find 연산: O(E α(V)) (α는 아커만 함수의 역함수)
- **공간 복잡도**: O(V + E)

## 🚀 주요 최적화

1. **경로 압축 (Path Compression)**: Find 연산 시 경로상의 모든 노드가 직접 루트를 가리키도록 최적화
2. **랭크 기반 합집합 (Union by Rank)**: 작은 트리를 큰 트리 아래에 붙여 깊이 최소화
3. **메모리 효율성**: 필요한 만큼만 동적 할당하여 메모리 사용량 최소화

## 📖 사용 예제

### 기본 사용법

```bash
# 데모 실행
$ ./kruskal
=== Kruskal's Minimum Spanning Tree Algorithm ===
No input file provided. Running demonstration...

=== Demo: Creating sample graph ===
Creating graph with 6 vertices and 9 edges...

=== Graph Information ===
Vertices: 6
Edges: 9/9

=== Edge List ===
Edge 1: (0) -- 4 -- (1)
Edge 2: (0) -- 3 -- (2)
...

=== Kruskal Algorithm Execution ===
Processing edges in order of weight:
Considering edge: (1) -- 1 -- (2) ... ACCEPTED (MST edge 1)
Considering edge: (1) -- 2 -- (3) ... ACCEPTED (MST edge 2)
...

=== Minimum Spanning Tree ===
Vertices: 6
Edges: 5
Total Weight: 11
```

## 🧪 테스트

프로젝트에 포함된 예제 파일들로 테스트할 수 있습니다:

```bash
./kruskal examples/graph1.txt  # 6개 정점, 9개 간선
./kruskal examples/graph2.txt  # 4개 정점, 5개 간선
./kruskal examples/graph3.txt  # 5개 정점, 7개 간선
```

## 📚 참고 자료

- [아키텍처 설계 문서](docs/architecture.md)
- 크루스칼 알고리즘 위키피디아
- Introduction to Algorithms (CLRS) - Chapter 23

## 🤝 기여하기

1. Fork the project
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📄 라이선스

이 프로젝트는 MIT 라이선스 하에 배포됩니다. 자세한 내용은 `LICENSE` 파일을 참조하세요.

## ✨ 향후 계획

- [ ] 단위 테스트 추가
- [ ] 프림 알고리즘과의 성능 비교
- [ ] 그래프 시각화 기능
- [ ] 더 큰 그래프 처리 최적화
- [ ] 병렬 처리 지원