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

typedef struct StackNode {
	int row;
	int col;
	int next_dir;
} StackNode;

int visited[MAX_ROW][MAX_COL] = {0};

int dr[4] = {-1, 0, 1, 0}; // 上右下左
int dc[4] = {0, 1, 0, -1};

int valid(int row, int col) {
	return row >= 0 && row < MAX_ROW && col >= 0 && col < MAX_COL && 
	       maze[row][col] == 0 && !visited[row][col];
}


void dfs(int start_r,int start_c,int end_r,int end_c){
	StackNode stack[MAX_ROW * MAX_COL];
	int top = -1;

	top++;
	stack[top].row = start_r;
	stack[top].col = start_c;
	stack[top].next_dir = 0;
	visited[start_r][start_c] = 1;

	while(top >= 0){
		StackNode *current = &stack[top];

		// 如果到达终点，打印路径并返回
		if(current->row == end_r && current->col == end_c){
			printf("Path found:\n");
			for(int i = top; i >= 0; i--){
				printf("(%d, %d)\n", stack[i].row, stack[i].col);
			}
			return;
		}

		if(current->next_dir < 4){
			int new_row = current->row + dr[current->next_dir];
			int new_col = current->col + dc[current->next_dir];
			current->next_dir++;

			
			if(valid(new_row, new_col)){
				top++;
				stack[top].row = new_row;
				stack[top].col = new_col;
				stack[top].next_dir = 0;
				visited[new_row][new_col] = 1;
			}
		} else {
			// 回退
			visited[current->row][current->col] = 0; // 标记为未访问
			top--;
		}
	}

	printf("No path!\n");

}

int main(void)
{
	// TODO: 在这里添加你的代码
	// dfs算法，使用栈来实现
	dfs(0, 0, 4, 4);

	return 0;
}
