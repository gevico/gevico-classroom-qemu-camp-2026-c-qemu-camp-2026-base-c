#include "simple_tree.h"

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

Queue* create_queue() {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

void enqueue(Queue *q, TreeNode *tree_node) {
    QueueNode *node = malloc(sizeof(*node));
    node->tree_node = tree_node;
    node->next = NULL;
    if (q->rear == NULL) q->front = node;
    else q->rear->next = node;
    q->rear = node;
}

TreeNode* dequeue(Queue *q) {
    if (q->front == NULL) return NULL;
    QueueNode *node = q->front;
    TreeNode *tree_node = node->tree_node;
    q->front = node->next;
    if (q->front == NULL) q->rear = NULL;
    free(node);
    return tree_node;
}

bool is_empty(Queue *q) {
    return q->front == NULL;
}

void free_queue(Queue *q) {
    while (!is_empty(q)) {
        dequeue(q);
    }
    free(q);
}

TreeNode* build_tree_by_level(int *level_order, int size) {
    if (size <= 0 || level_order[0] == INT_MIN) return NULL;
    TreeNode *root = calloc(1, sizeof(*root));
    Queue *q = create_queue();
    int index = 1;
    root->val = level_order[0];
    enqueue(q, root);
    while (!is_empty(q) && index < size) {
        TreeNode *parent = dequeue(q);
        if (level_order[index] != INT_MIN) {
            parent->left = calloc(1, sizeof(*parent->left));
            parent->left->val = level_order[index];
            enqueue(q, parent->left);
        }
        index++;
        if (index < size && level_order[index] != INT_MIN) {
            parent->right = calloc(1, sizeof(*parent->right));
            parent->right->val = level_order[index];
            enqueue(q, parent->right);
        }
        index++;
    }
    free_queue(q);
    return root;
}

void preorder_traversal(TreeNode *root) {
    if (root == NULL) return;
    printf("%d ", root->val);
    preorder_traversal(root->left);
    preorder_traversal(root->right);
}

void preorder_traversal_iterative(TreeNode *root) {
    TreeNode *stack[128];
    int top = 0;
    if (root == NULL) return;
    stack[top++] = root;
    while (top > 0) {
        TreeNode *node = stack[--top];
        printf("%d ", node->val);
        if (node->right != NULL) stack[top++] = node->right;
        if (node->left != NULL) stack[top++] = node->left;
    }
}

void free_tree(TreeNode *root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}
