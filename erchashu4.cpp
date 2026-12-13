#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct Point {
    char data;
    struct Point* lchild, * rchild;
} Point, * Tree;

void CreateTree(Tree* T) {
    char ch;
    if (scanf(" %c", &ch) != 1) { *T = NULL; return; }
    if (ch == '#') { *T = NULL; }
    else {
        *T = (Tree)malloc(sizeof(Point));
        (*T)->data = ch;
        CreateTree(&((*T)->lchild));
        CreateTree(&((*T)->rchild));
    }
}

void PostOrderTraverse(Tree T) {
    if (T != NULL) {
        PostOrderTraverse(T->lchild);
        PostOrderTraverse(T->rchild);
        printf("%c ", T->data);
    }
}

int main() {
    Tree T = NULL;
    printf("请输入先序序列: \n");
    CreateTree(&T);
    printf("后序遍历结果: ");
    PostOrderTraverse(T);
    printf("\n");
    return 0;
}