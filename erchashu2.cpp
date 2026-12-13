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

void PreOrderTraverse(Tree T) {
    if (T != NULL) {
        printf("%c ", T->data);
        PreOrderTraverse(T->lchild);
        PreOrderTraverse(T->rchild);
    }
}

int main() {
    Tree T = NULL;
    printf("请输入先序序列: \n");
    CreateTree(&T);
    printf("先序遍历结果: ");
    PreOrderTraverse(T);
    printf("\n");
    return 0;
}