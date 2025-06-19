import matplotlib.pyplot as plt

def load_path(filename):
    with open(filename, 'r') as f:
        lines = f.readlines()
        return [tuple(map(float, line.split())) for line in lines]

def load_obstacles(filename):
    with open(filename, 'r') as f:
        lines = f.readlines()
        num_obs = int(lines[0].strip())
        obstacles = []
        for i in range(1, num_obs+1):
            x1, y1, x2, y2 = map(float, lines[i].split())
            obstacles.append((x1, y1, x2, y2))
        return obstacles

# 세 경로 파일 각각 로드
paths = {}
for name in ["A", "D", "R"]:
    path = load_path(f"path_{name}.txt")
    paths[name] = path

# 장애물 파일 로드
obstacles = load_obstacles("map.txt")

plt.figure(figsize=(6, 6))

# 각 경로를 다른 색과 라벨로 그리기
colors = {"A": "blue", "D": "green", "R":"orange"}
for name, path in paths.items():
    x, y = zip(*path)
    plt.plot(x, y, marker='o', label=f"Path {name}", color=colors.get(name, "black"))

# 장애물 표시 (빨간색 사각형)
for (x1, y1, x2, y2) in obstacles:
    width = x2 - x1
    height = y2 - y1
    plt.gca().add_patch(plt.Rectangle((x1, y1), width, height, color='red', alpha=0.5))

# 격자 표시 (1칸씩)
plt.grid(True, which='both', color='gray', linestyle='--', linewidth=0.5)
plt.xticks(range(0, 22, 1))
plt.yticks(range(0, 22, 1))

plt.xlim(0, 21)
plt.ylim(0, 21)
plt.title("Shortest Paths with Obstacles")
plt.xlabel("X")
plt.ylabel("Y")
plt.legend()
plt.gca().invert_yaxis()  # 좌상단 원점일 경우
plt.gca().set_aspect('equal', adjustable='box')  # 비율 1:1 유지

plt.show()
