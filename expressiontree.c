#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Definition of a tree node
struct Node {
    char data;
    struct Node* left;
    struct Node* right;
};

// Stack implementation for Node pointers
struct Node* stack[50];
int top = -1;

void push(struct Node* node) {
    stack[++top] = node;
}

struct Node* pop() {
    if (top == -1)
        return NULL;
    return stack[top--];
}

// Function to create a new node
struct Node* createNode(char val) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Function to construct an expression tree from a postfix expression
struct Node* constructTree(char postfix[]) {
    struct Node *t, *t1, *t2;

    for (int i = 0; postfix[i] != '\0'; i++) {
        // If operand, push to stack
        if (isalnum(postfix[i])) {
            t = createNode(postfix[i]);
            push(t);
        }
        // If operator, pop two operands and link
        else {
            t = createNode(postfix[i]);
            t1 = pop(); // Right child
            t2 = pop(); // Left child

            t->right = t1;
            t->left = t2;

            push(t);
        }
    }

    // The remaining element in stack is the root
    return pop();
}

// Pre-order traversal produces the Prefix expression
void preorder(struct Node* root) {
    if (root != NULL) {
        printf("%c", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// Post-order traversal produces the Postfix expression
void postorder(struct Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%c", root->data);
    }
}

// In-order traversal produces the Infix expression (optional verification)
void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%c", root->data);
        inorder(root->right);
    }
}

int main() {
    char postfix[50];

    printf("Enter a postfix expression: ");
    scanf("%s", postfix);

    struct Node* root = constructTree(postfix);

    printf("\n--- Traversal Results ---");
    printf("\nInfix Equivalent   : ");
    inorder(root);

    printf("\nPrefix Equivalent  : ");
    preorder(root);

    printf("\nPostfix Equivalent : ");
    postorder(root);
    printf("\n");

    return 0;
}
