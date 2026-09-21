#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STACK_SIZE 100
#define MAX_STR_LEN 100

// global final_string buffer to hold the actual current string
char final_string[MAX_STR_LEN] = "";

typedef struct {
    char *text;
    int action_type; // 0 for insertion, 1 for deletion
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
    Action emptyAction = {NULL, 0};
    if (!isEmpty(s)) {
        return s->data[(s->top)--];
    }
    return emptyAction;
}

// clears the stack and frees the dynamically allocated strings
void clear(Stack *s) {
    while (!isEmpty(s)) {
        Action action = pop(s);
        free(action.text);
    }
}

void printCurrentString() {
    printf("Result: %s\n\n", final_string);
}

void insertText(char *text) {
    // append to final_string
    strcat(final_string, text);
    
    Action newAction;
    newAction.text = (char *)malloc(strlen(text) + 1);
    if (newAction.text == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    strcpy(newAction.text, text);
    newAction.action_type = 0; // insertion type
    
    push(&undoStack, newAction);
    clear(&redoStack);
    
    printf("Action: type '%s'\n", text);
    printCurrentString();
}

void deleteText(char *text) {
    // remove from the end of the final_string if it matches
    int final_str_len = strlen(final_string);
    int text_len = strlen(text);
    
    if (final_str_len >= text_len) {
        final_string[final_str_len - text_len] = '\0';
    }

    Action newAction;
    newAction.text = (char *)malloc(strlen(text) + 1);
    if (newAction.text == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    strcpy(newAction.text, text);
    newAction.action_type = 1; // deletion type
    
    push(&undoStack, newAction);
    clear(&redoStack);
    
    printf("Action: delete '%s'\n", text);
    printCurrentString();
}

void performAction(char* text, char* action_type) {
    if (action_type == "write") insertText(text);
    if (action_type == "delete") deleteText(text);
}

void undo() {
    if (isEmpty(&undoStack)) {
        printf("Nothing to undo!\n\n");
        return;
    }
    
    Action action = pop(&undoStack);
    
    if (action.action_type == 0) {
        // undo an insertion by cutting it off the end
        int final_str_len = strlen(final_string);
        int text_len = strlen(action.text);
        if (final_str_len >= text_len) {
            final_string[final_str_len - text_len] = '\0';
        }
        printf("Action: Undo insertion of '%s'\n", action.text);
    } else {
        // undo a deletion by re-appending the text
        strcat(final_string, action.text);
        printf("Action: Undo deletion of '%s'\n", action.text);
    }
    
    push(&redoStack, action);
    printCurrentString();
}

void redo() {
    if (isEmpty(&redoStack)) {
        printf("Nothing to redo!\n\n");
        return;
    }
    
    Action action = pop(&redoStack);
    
    if (action.action_type == 0) {
        // redo an insertion by re-appending
        strcat(final_string, action.text);
        printf("Action: Redo insertion of '%s'\n", action.text);
    } else {
        // redo a deletion by cutting it off again
        int final_str_len = strlen(final_string);
        int text_len = strlen(action.text);
        if (final_str_len >= text_len) {
            final_string[final_str_len - text_len] = '\0';
        }
        printf("Action: Redo deletion of '%s'\n", action.text);
    }
    
    push(&undoStack, action);
    printCurrentString();
}

int main() {
    undoStack.top = -1;
    redoStack.top = -1;

    // test sequence matching your requirement
    performAction("lorem", "write");
    performAction(" ipsum", "write");
    performAction(" ipsum", "delete");
    
    undo();
    undo();
    redo();

    // clean up memory before exiting
    clear(&undoStack);
    clear(&redoStack);
    
    return 0;
}