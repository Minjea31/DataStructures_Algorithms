# 자료구조 및 알고리즘 실습

본 프로젝트는 충북대학교 지능로봇공학과 2021042040 김민재가 구현한 자료구조 및 알고리즘 실습 과제 모음입니다. 각 알고리즘은 C++ 또는 Python으로 구현되었으며, 기본 자료구조를 직접 구현하고 시각화도 포함되어 있습니다.


## 예제 실행

Windows에서 Visual Studio의 C++ 데스크톱 개발 도구로 실행할 예제의 솔루션을 엽니다.

| 예제 | 솔루션 |
| --- | --- |
| 스택 계산기 | [Algorithm.sln](Algorithm/Algorithm.sln) |
| 연결 리스트 다항식 | [Polylist.sln](Polylist/Polylist.sln) |
| 최장 공통 부분 수열 | [LCS.sln](LCS/LCS.sln) |
| 너비 우선 탐색 | [BFS.sln](BFS/BFS.sln) |
| 경로 탐색 | [PathPlanning.sln](PathPlanning/PathPlanning.sln) |

---

## ✅ 사칙연산 계산기 (Stack 기반)

- **파일**: `stack.h`, `stack.cpp`, `main.cpp`
- **내용**:
  - 중위 표기식을 후위 표기식으로 변환
  - 후위 표기식을 계산하여 결과 출력
  - 괄호 누락, 연산자 오류, 0으로 나누기 등의 예외처리 포함
- **예시 실행**:
  ```
  수식 입력: (3 + 4) * 2
  후위 표기식: 3 4 + 2 *
  result : 14
  ```

---

## ✅ 다항식 연산 (Linked List 기반)

- **파일**: `PolyList.h`, `PolyList.cpp`, `main.cpp`
- **기능**:
  - 다항식 입력 시 파싱 및 유효성 검사
  - 덧셈 및 곱셈 결과 출력
  - 계수, 지수 기준 내림차순 정렬
- **예시 실행**:
  ```
  다항식을 입력하세요 : 2x^2 + 3x + 4
  다항식을 입력하세요 : x^2 - x + 1

  덧셈결과 : 3x^2 + 2x + 5
  곱셈결과 : 2x^4 + x^3 + 3x^2 + x + 4
  ```

---

## ✅ LCS (최장 공통 부분 수열)

- **파일**: `lcs.h`, `lcs.cpp`, `main.cpp`
- **기능**:
  - 두 문자열을 입력 받아 LCS 길이 및 LCS 문자열 출력
  - 유효한 DNA 염기(A,C,G,T)만 허용
- **예시 실행**:
  ```
  첫번째 문자열을 입력하시오 : ACCTGAG
  두번째 문자열을 입력하시오 : ACTGAC

  LCS 길이 : 5  
  LCS : ACTGA
  ```

---

## ✅ BFS (너비 우선 탐색)

- **파일**: `Adjacency_List.h`, `Adjacency_List.cpp`, `Queue.h`, `Queue.cpp`, `BFS.h`, `BFS.cpp`, `main.cpp`, `graph1.txt`
- **기능**:
  - 인접 행렬 텍스트 파일을 읽어 인접 리스트 생성
  - BFS 수행 후 각 정점까지의 경로와 거리 출력
- **예시 입력 (graph1.txt)**:
  ```
  8
  0 1 0 0 1 0 0 0
  1 0 0 0 0 1 0 0
  0 0 0 1 0 1 1 0
  ...
  ```
- **예시 실행**:
  ```
  1 -> 2 : 1
  1 -> 5 : 1
  1 -> 6 -> 3 : 2
  ...
  ```

---

## ✅ Path Planning (Dijkstra, A*, RRT*)

- **파일**:
  - 그래프 및 경로 탐색: `map.h`, `map.cpp`, `Dijkstra.h`, `Dijkstra.cpp`, `Astar.h`, `Astar.cpp`, `RandomTree.h`, `RandomTree.cpp`, `RRTStar.h`, `RRTStar.cpp`, `main.cpp`
  - 우선순위 큐: `PriorityQueue.h`, `PriorityQueue.cpp`
  - 맵 파일: `map.txt`
  - 경로 시각화: `print_map.py`, `print_path_tree.py`, `print_path_ADR.py`
- **기능**:
  - 맵에서 장애물을 고려한 경로 탐색
  - 세 가지 알고리즘 지원:
    - Dijkstra: 정확한 최단 경로
    - A*: 휴리스틱 기반 효율적 탐색
    - RRT*: 샘플 기반 무작위 경로 탐색
  - `path_D.txt`, `path_A.txt`, `path_R.txt`에 결과 저장
  - Python 파일로 시각화 지원
- **예시 실행**:
  ```
  1. Dijkstra
  2. A* (AStar)
  3. Random Tree (RRT)
  0. 종료
  ```

- **출력 예시**:
  ```
  다익스트라 경로를 path_D.txt에 저장했습니다.
  경로 길이: 27.2
  알고리즘 수행 시간: 10 밀리초
  ```

---

## 📊 PPT 발표 자료

각 알고리즘의 설명과 실행 결과는 아래 PPT로 정리되어 있습니다.

- [자구알_사칙연산_ppt.pptx](ppt/자구알_사칙연산_ppt.pptx)
- [자구알_다항식_ppt.pptx](ppt/자구알_다항식_ppt.pptx)
- [자구알_LCS.pptx](ppt/자구알_LCS.pptx)
- [자구알_BFS.pptx](ppt/자구알_BFS.pptx)
- [자구알_PathPlanning.pptx](ppt/자구알_PathPlanning.pptx)

---

## 📁 폴더 구조 예시

```
├── Algorithm/
│   ├── stack.h / stack.cpp / main.cpp
│
├── Polylist/
│   ├── PolyList.h / PolyList.cpp / main.cpp
│
├── LCS/
│   ├── lcs.h / lcs.cpp / main.cpp
│
├── BFS/
│   ├── Adjacency_List.* / Queue.* / BFS.* / main.cpp / graph1.txt
│
├── PathPlanning/
│   ├── map.* / AStar.* / Dijkstra.* / RandomTree.* / RRTStar.* / PriorityQueue.* / main.cpp
│   ├── path_A.txt / path_D.txt / path_R.txt / Path_T.txt / map.txt
│   ├── print_map.py / print_path_tree.py / print_path_ADR.py
├── ppt/
│   ├── 자구알_사칙연산_ppt.pptx
│   ├── 자구알_다항식_ppt.pptx
│   ├── 자구알_LCS.pptx
│   ├── 자구알_BFS.pptx
│   └── 자구알_PathPlanning.pptx
```
