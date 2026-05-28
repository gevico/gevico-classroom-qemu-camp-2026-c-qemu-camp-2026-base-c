#include <stdio.h>

#define MAX_ROW 5
#define MAX_COL 5

int maze[MAX_ROW][MAX_COL] = {
	{0, 1, 0, 0, 0},
	{0, 1, 0, 1, 0},
	{0, 0, 0, 0, 0},
	{0, 1, 1, 1, 0},
	{0, 0, 0, 1, 0},
};

typedef struct Point {
	int row;
	int col;
} Point;

int visited[MAX_ROW][MAX_COL] = {0};
Point parent[MAX_ROW][MAX_COL];

int dr[4] = {-1, 0, 1, 0}; // 上右下左
int dc[4] = {0, 1, 0, -1};

int valid(int row, int col)
{
	return row >= 0 && row < MAX_ROW && col >= 0 && col < MAX_COL &&
	       maze[row][col] == 0 && !visited[row][col];
}

void bfs(int start_r, int start_c, int end_r, int end_c)
{
	Point queue[MAX_ROW * MAX_COL];
	int front = 0;
	int rear = 0;
	int found = 0;

	for (int i = 0; i < MAX_ROW; i++) {
		for (int j = 0; j < MAX_COL; j++) {
			parent[i][j].row = -1;
			parent[i][j].col = -1;
		}
	}

	queue[rear].row = start_r;
	queue[rear].col = start_c;
	rear++;
	visited[start_r][start_c] = 1;

	while (front < rear) {
		Point current = queue[front];
		front++;

		if (current.row == end_r && current.col == end_c) {
			found = 1;
			break;
		}

		for (int i = 0; i < 4; i++) {
			int new_row = current.row + dr[i];
			int new_col = current.col + dc[i];

			if (valid(new_row, new_col)) {
				visited[new_row][new_col] = 1;
				parent[new_row][new_col] = current;
				queue[rear].row = new_row;
				queue[rear].col = new_col;
				rear++;
			}
		}
	}

	if (!found) {
		printf("No path!\n");
		return;
	}

	printf("Path found:\n");

	Point current = {end_r, end_c};
	while (current.row != -1 && current.col != -1) {
		printf("(%d, %d)\n", current.row, current.col);
		current = parent[current.row][current.col];
	}
}

int main(void)
{
	bfs(0, 0, 4, 4);

	return 0;
}
