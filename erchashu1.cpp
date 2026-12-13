#define _CRT_SECURE_NO_WARNINIGS
#include <stdio.h>
#include <stdlib.h>
typedef struct point {
	char data;
	struct point* lchild, * rchild;
}point, * tree;
void creactetree(tree* t) {
	char ch;
	if (scanf(" %c", &ch) != 1) {
		*t = NULL;
		return;
	}
	if (ch == '#') {
		*t = NULL;
	}
	else {
		*t = (tree)malloc(sizeof(point));
		if (!*t) {
			printf("内存分配失败\n");
			exit(1);
		}
		(*t)->data = ch;
		creactetree(&((*t)->lchild));
		creactetree(&((*t)->rchild));
	}
}
void bianli(tree t) {
	if (t != NULL) {
		printf("%c", t->data);
		bianli(t->lchild);
		bianli(t->rchild);
	}
}
int main() {
	tree t = NULL;
	printf("请输入先序序列：\n");
	creactetree(&t);
	printf("二叉树建立成功");
	printf("验证遍历结果");
	bianli(t);
	return 0;
}