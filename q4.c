#include <stdio.h>
#include <stdlib.h>

void push(int *top, int stack[], int max,int value) {
     
    printf("\nPlease enter the number you want to push onto the stack: ");
    scanf("%d", &value);
    
    if (*top == max - 1) {
        printf("\nThe stack is full; can't push %d\n", value);
        return; 
    }
    stack[++(*top)] = value;
    printf("\nThe number %d has been added to the stack\n", value);
}

void pop(int *top, int stack[]) {
    if (*top < 0) {
        printf("\n number couldn't be removed because the stack is empty\n");
        return; 
    }
    int value = stack[(*top)--];
    printf("Popped value: %d\n", value);
}

void peek(int *top, int stack[]) {
    if (*top < 0) {
        printf("\nThe stack is empty\n");
        return; 
    }
    int value = stack[*top];
    printf("The top element of the stack is %d\n", value);
}

void display(int *top, int stack[]) {
    if (*top == -1) {
        printf("\nThe stack is empty\n");
        return; 
    }
    printf("Stack elements:\n");
    for (int i = 0; i <= *top; i++) { 
        printf("Element %d: %d\n", i + 1, stack[i]);
    }
}

int main() {
    int max = 10;
    int stack[max];
    int top = -1; 
    int choose;
    int value;
    while (1) {
        printf("\nMenu");
        printf("\n1. Push");
        printf("\n2. Pop");
        printf("\n3. Peek");
        printf("\n4. Display");
        printf("\n5. Exit");
        printf("\nPlease enter your choice: ");
        scanf("%d", &choose);

        switch (choose) {
            case 1:
                push(&top, stack, max,value);
                break;
            case 2:
                pop(&top, stack);
                break;
            case 3:
                peek(&top, stack);
                break;
            case 4:
                display(&top, stack);
                break;
            case 5:
                printf("\nExiting the program\n");
                return 0;
            default:
                printf("\nYou have entered an incorrect choice\n");
                break;
        }
    }

    return 0;
}