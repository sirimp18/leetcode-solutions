#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

bool isValid(char* s) {
    int len = strlen(s);
    
    // An odd length string can never have matching pairs
    if (len % 2 != 0) return false;

    // Stack to store open brackets
    char* stack = (char*)malloc(len * sizeof(char));
    int top = -1;

    for (int i = 0; i < len; i++) {
        char ch = s[i];

        // Push open brackets onto the stack
        if (ch == '(' || ch == '[' || ch == '{') {
            stack[++top] = ch;
        } 
        // For closing brackets, check matching top element
        else {
            if (top == -1) {
                free(stack);
                return false; // Closing bracket with no corresponding open bracket
            }
            
            char topChar = stack[top--];
            if ((ch == ')' && topChar != '(') ||
                (ch == ']' && topChar != '[') ||
                (ch == '}' && topChar != '{')) {
                free(stack);
                return false; // Mismatched brackets
            }
        }
    }

    // Valid if all open brackets were properly closed (stack is empty)
    bool result = (top == -1);
    free(stack);
    return result;
}