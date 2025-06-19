import matplotlib.pyplot as plt

def load_edges(filename):
    """파일에서 트리 간선 데이터를 로드합니다."""
    with open(filename, 'r') as f:
        lines = f.readlines()
        edges = []
        for line in lines:
            if line.strip():  # 빈줄 무시
                x1, y1, x2, y2 = map(float, line.split())
                edges.append((x1, y1, x2, y2))
        return edges

def load_obstacles(filename):
    """파일에서 장애물 데이터를 로드합니다."""
    with open(filename, 'r') as f:
        lines = f.readlines()
        num_obs = int(lines[0].strip())  # 첫 번째 줄은 장애물 개수
        obstacles = []
        for i in range(1, num_obs + 1):  # 장애물 좌표들 로드
            x1, y1, x2, y2 = map(float, lines[i].split())
            obstacles.append((x1, y1, x2, y2))
        return obstacles

# 데이터 로드
edges = load_edges("Path_T.txt")
obstacles = load_obstacles("map.txt")

plt.figure(figsize=(8, 8))

# 트리 간선 그리기 (파란색 선)
for x1, y1, x2, y2 in edges:
    plt.plot([x1, x2], [y1, y2], 'b-', markersize=3, linewidth=1)

# 간선 끝점 모두 찍기 (빨간색 점)
points_x = []
points_y = []
for x1, y1, x2, y2 in edges:
    points_x.extend([x1, x2])
    points_y.extend([y1, y2])
plt.scatter(points_x, points_y, c='red', s=15, label='Nodes')

# 장애물 그리기 (연한 붉은색 반투명 사각형)
for (x1, y1, x2, y2) in obstacles:
    width = x2 - x1
    height = y2 - y1
    plt.gca().add_patch(plt.Rectangle((x1, y1), width, height, color='red', alpha=0.3))

# 격자 표시 (1칸씩, 0~20)
plt.grid(True, which='both', color='gray', linestyle='--', linewidth=0.5)
plt.xticks(range(0, 22))
plt.yticks(range(0, 22))
plt.xlim(0, 20)
plt.ylim(0, 20)
plt.title("RRT Tree with Obstacles and Nodes")
plt.xlabel("X")
plt.ylabel("Y")
plt.legend(loc='upper left')
plt.gca().invert_yaxis()
plt.gca().set_aspect('equal', adjustable='box')

plt.show()
