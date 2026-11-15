#include <stdio.h>
#define V 3

int graph[V][V];

void display() {
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

void insert_edge(int x, int y) {
    graph[x][y] = 1;
    graph[y][x] = 1;
}

int main() {
    display();
    insert_edge(0, 1);
    insert_edge(1, 1);
    insert_edge(2, 1);
    display();
}