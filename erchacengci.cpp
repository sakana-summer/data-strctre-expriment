#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    char data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

#define MAX_QUEUE_SIZE 100
typedef struct {
    TreeNode* items[MAX_QUEUE_SIZE];
    int front;
    int rear;
} Queue;

void initQueue(Queue* q) { q->front = 0; q->rear = 0; }
int isEmpty(Queue* q) { return q->front == q->rear; }
void enqueue(Queue* q, TreeNode* node) { q->items[q->rear++] = node; }
TreeNode* dequeue(Queue* q) { return q->items[q->front++]; }

TreeNode* createTree() {
    char ch;
    scanf(" %c", &ch);
    if (ch == '#') return NULL;
    TreeNode* T = (TreeNode*)malloc(sizeof(TreeNode));
    if (T == NULL) return NULL;   
    T->data = ch;
    T->left = createTree();
    T->right = createTree();
    return T;
}

void levelOrder(TreeNode* root) {
    if (root == NULL) return;
    Queue q;
    initQueue(&q);
    enqueue(&q, root);
    while (!isEmpty(&q)) {
        TreeNode* current = dequeue(&q);
        printf("%c ", current->data);
        if (current->left != NULL) enqueue(&q, current->left);
        if (current->right != NULL) enqueue(&q, current->right);
    }
    printf("\n");
}

int countNodes(TreeNode* root) {
    if (root == NULL) return 0;
    return countNodes(root->left) + countNodes(root->right) + 1;
}

int countLeaves(TreeNode* root) {
    if (root == NULL) return 0;
    if (root->left == NULL && root->right == NULL) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

int getDepth(TreeNode* root) {
    if (root == NULL) return 0;
    int leftDepth = getDepth(root->left);
    int rightDepth = getDepth(root->right);
    return (leftDepth > rightDepth ? leftDepth : rightDepth) + 1;
}

int main() {
    printf("请输入先序遍历序列( ABC##D##EF###)：\n");
    TreeNode* root = createTree();

    printf("\n--- 测试结果 ---\n");
    printf("1. 层次遍历结果: ");
    levelOrder(root);
    printf("2. 结点总数: %d\n", countNodes(root));
    printf("3. 叶子结点总数: %d\n", countLeaves(root));
    printf("4. 二叉树深度: %d\n", getDepth(root));

    return 0;
}