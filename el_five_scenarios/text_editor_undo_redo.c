#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STACK_SIZE 100
#define MAX_STR_LEN 50

typedef struct {
    char text[MAX_STR_LEN];
} Action;

typedef struct {
    Action data[MAX_STACK_SIZE];
    int top;
} Stack;

Stack undoStack;
Stack redoStack;

int isFull(Stack *s) {
    return s->top == MAX_STACK_SIZE - 1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, Action action) {
    if (!isFull(s)) {
        s->data[++(s->top)] = action;
    }
}

Action pop(Stack *s) {
    Action emptyAction = {""};
    if (!isEmpty(s)) {
        return s->data[(s->top)--];
    }
    return emptyAction;
}

void clear(Stack *s) {
    s->top = -1;
}

void performAction(char *actionText) {
    Action newAction;
    strcpy(newAction.text, actionText);
    
    push(&undoStack, newAction);
    
    clear(&redoStack);
    
    printf("Action performed: %s\n", newAction.text);
}

void undo() {
    if (isEmpty(&undoStack)) {
        printf("Nothing to undo!\n");
        return;
    }
    
    Action action = pop(&undoStack);
    push(&redoStack, action);
    
    printf("Undid action: %s\n", action.text);
}

// Re-applies the last undone action
void redo() {
    if (isEmpty(&redoStack)) {
        printf("Nothing to redo!\n");
        return;
    }
    
    Action action = pop(&redoStack);
    push(&undoStack, action);
    
    printf("Redid action: %s\n", action.text);
}

int main() {
    undoStack.top = -1;
    redoStack.top = -1;

    performAction("Typed 'Hello'");
    performAction("Typed ' World'");
    
    undo();
    redo();
    
    performAction("Deleted ' World'");
    redo();
    
    return 0;
}