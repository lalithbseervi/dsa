#include <stdio.h>
#include <string.h>
#define MAX 5

typedef struct {
    char pages[MAX][100];
    int top;
} BrowserHistory;

void visit(BrowserHistory *b, char page[]) {
    if (b->top == MAX - 1) {
        printf("Cannot visit more pages\n");
        return;
    }
    b->top++;
    strcpy(b->pages[b->top], page);
    printf("Visited: %s\n", page);
}

void go_back(BrowserHistory *b) {
    if (b->top <= 0) {
        printf("No sites to go back to\n");
        return;
    }

    b->top--;
    printf("Went back to: %s\n", b->pages[b->top]);
}

void main() {
    BrowserHistory bh;
    bh.top = -1;

    visit(&bh, "google.com");
    visit(&bh, "youtube.com");
    visit(&bh, "pesuacademy.com");

    go_back(&bh);
}