#include <stdio.h>
#define V 3

int graph[V][V];
char vertices[V] = { 'A', 'B', 'C' };

void display() {
    for (int i = 0; i < V; i++) {
        printf("%c: ", vertices[i]);
        for (int j = 0; j < V; j++) {
            if (graph[i][j] == 1) {
                printf("%c -> ", vertices[j]);
            }
        }
        printf("NULL\n");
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