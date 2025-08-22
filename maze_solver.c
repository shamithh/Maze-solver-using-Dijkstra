#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define ROW 5
#define COL 5
#define INF INT_MAX

typedef struct {
    int row, col;
} Point;

int is_valid(int row, int col, int maze[ROW][COL]) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && maze[row][col] == 0);
}

int min_distance(int dist[ROW][COL], int visited[ROW][COL]) {
    int min = INF, min_row = -1, min_col = -1;

    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (!visited[i][j] && dist[i][j] < min) {
                min = dist[i][j];
                min_row = i;
                min_col = j;
            }
        }
    }

    return min_row * COL + min_col;
}

void dijkstra(int maze[ROW][COL], Point start, Point end) {
    int dist[ROW][COL], visited[ROW][COL] = {0};
    Point parent[ROW][COL];
    int dir[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};

    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++)
            dist[i][j] = INF;

    dist[start.row][start.col] = 0;
    parent[start.row][start.col] = start;

    while (1) {
        int u = min_distance(dist, visited);
        if (u == -1) break;
        int r = u / COL, c = u % COL;

        visited[r][c] = 1;
        if (r == end.row && c == end.col) break;

        for (int i = 0; i < 4; i++) {
            int nr = r + dir[i][0], nc = c + dir[i][1];
            if (is_valid(nr, nc, maze) && !visited[nr][nc]) {
                if (dist[r][c] + 1 < dist[nr][nc]) {
                    dist[nr][nc] = dist[r][c] + 1;
                    parent[nr][nc] = (Point){r, c};
                }
            }
        }
    }

    // Print shortest path
    if (dist[end.row][end.col] == INF) {
        printf("No path found.\n");
        return;
    }

    printf("Shortest path length: %d\n", dist[end.row][end.col]);
    Point path[ROW * COL];
    int path_len = 0;
    for (Point p = end; !(p.row == start.row && p.col == start.col); p = parent[p.row][p.col]) {
        path[path_len++] = p;
    }
    path[path_len++] = start;

    printf("Path (reversed):\n");
    for (int i = path_len - 1; i >= 0; i--) {
        printf("(%d, %d)\n", path[i].row, path[i].col);
    }
}

int main() {
    int maze[ROW][COL] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 1, 1, 0},
        {1, 0, 0, 0, 0}
    };

    Point start = {0, 0};
    Point end = {4, 4};

    dijkstra(maze, start, end);
    return 0;
}
