#include <stdio.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

int precedence(char ch) {
    switch (ch) {
        case '(':
        case ')':
        case '^':
            return 3;
        
        case '*':
        case '/':
        case '%':
            return 2;
        
        case '+':
        case '-':
            return 1;

        default:
            break;
    }
}

void infixtopostfix(char *infix, char* postfix) {
    int k = 0;
    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isalnum(ch)) {
            postfix[k++] = ch;
        } else if (ch == '(') {
            stack[++top] = ch;
        } else if (ch == ')') {
            while (top != -1 && stack[top] != '(') {
                postfix[k++] = stack[top--];
            } 
            top--;
        } else {
            while (precedence(stack[top]) >= precedence(ch) && top != -1) {
                postfix[k++] = stack[top--];
            }
            stack[++top] = ch;
        }
    }

    while (top != -1)
        postfix[k++] = stack[top--];
    postfix[k] = '\0';
}

void main() {
    char *infix[MAX], *postfix[MAX];
    *infix = "(A + B) * C";
    infixtopostfix(infix, postfix);
    printf("Postfix: %s", postfix);
}