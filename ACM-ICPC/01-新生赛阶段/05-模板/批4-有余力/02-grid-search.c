/*
网格 DFS / BFS 入门
第一行 h w（1 ≤ h, w ≤ 100），接下来 h 行每行 w 个字符，0 表示空地、1 表示障碍。
从左上角 (1,1) 走到右下角 (h,w)，只能上下左右移动、不能穿障碍，求最少步数；走不到输出 -1。
（起点和终点保证是空地。）
样例：
输入：
3 3
000
010
000
输出：
4
*/

#include <stdio.h>

int main(void) {
	int h,w;
	scanf("%d %d",&h,&w);
	
	int dist[h][w];
	int grid[h][w];
	int i,j;
	struct Node {int x,y;};
	struct Node q[h*w];
	int front=0,rear=0;
	int dir[4][2]= {{1,0},{-1,0},{0,-1},{0,1}};
	
	for (i=0;i<h;i++) {
		for (j=0;j<w;j++) {
			scanf("%1d",&grid[i][j]);
		}
	}
	
	for (i=0;i<h;i++) {
		for (j=0;j<w;j++) {
			dist[i][j]=-1;
		}
	}
	
	q[rear].x=0;
	q[rear].y=0;
	rear++;
	dist[0][0]=0;
	
	while (front<rear) {
		int x=q[front].x;
		int y=q[front].y;
		front++;
		
		if (x==h-1&&y==w-1) {
			printf("%d\n",dist[x][y]);
			return 0;
		}
		
		for (int k=0;k<4;k++) {
			int nx=x+dir[k][0];
			int ny=y+dir[k][1];
			
			if (nx<0||nx>=h||ny<0||ny>=w) {
				continue;
			} else if (grid[nx][ny]==1) {
				continue;
			} else if (dist[nx][ny]!=-1) {
				continue;
			} else {
				dist[nx][ny]=dist[x][y]+1;
				q[rear].x=nx;
				q[rear].y=ny;
				rear++;
			}
		}
	}
	
	printf("-1\n");
	return 0;
}