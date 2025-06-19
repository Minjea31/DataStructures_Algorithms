import matplotlib.pyplot as plt

def load_obstacles_from_mapfile(filename):
    with open(filename, 'r') as f:
        num_obs = int(f.readline().strip())
        obstacles = []
        for _ in range(num_obs):
            l, t, r, b = map(float, f.readline().split())
            # 오른쪽과 아래쪽 좌표는 C++에서 1 빼므로, 여기선 그대로 시각화
            width = r - l
            height = b - t
            obstacles.append((l, t, width, height))
        return obstacles

# 장애물 로드
obstacles = load_obstacles_from_mapfile("map.txt")

plt.figure(figsize=(6, 6))

# 장애물 사각형 시각화
for (x, y, w, h) in obstacles:
    plt.gca().add_patch(plt.Rectangle((x, y), w, h, color='red', alpha=0.5))

# 격자 설정
plt.grid(True, which='both', color='gray', linestyle='--', linewidth=0.5)
plt.xticks(range(0, 22, 1))
plt.yticks(range(0, 22, 1))

plt.xlim(0, 21)
plt.ylim(0, 21)
plt.title("map.txt")
plt.xlabel("X")
plt.ylabel("Y")
plt.gca().invert_yaxis()  # 좌상단 원점 설정 시
plt.gca().set_aspect('equal', adjustable='box')  # 비율 고정

plt.show()


