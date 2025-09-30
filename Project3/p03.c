#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_IDX 4096

char tree[MAX_IDX];   

typedef struct { int data[10240]; int top; } Stack;
void s_init(Stack* s) { s->top = -1; }
int s_empty(Stack* s) { return s->top == -1; }
void s_push(Stack* s, int v) { s->data[++s->top] = v; }
int s_pop(Stack* s) { return s->data[s->top--]; }
int s_peek(Stack* s) { return s->data[s->top]; }

void parse(const char* s) {
    int parent[10240]; int ptop = -1;
    int idx = 0; 
    int n = strlen(s);
    for (int i = 0; i < n; i++) {
        char c = s[i];
        if (isalpha((unsigned char)c)) {
            if (idx == 0) { 
                idx = 1; tree[1] = c;
            }
            else {
                int parentIdx = parent[ptop];
                int left = parentIdx * 2, right = parentIdx * 2 + 1;
                if (!tree[left]) { tree[left] = c; idx = left; }
                else { tree[right] = c; idx = right; }
            }
        }
        else if (c == '(') {
            if (idx) parent[++ptop] = idx;
        }
        else if (c == ')') {
            if (ptop >= 0) ptop--;
        }
    }
}

void preorder_iter(int root) {
    Stack st; s_init(&st);
    if (!tree[root]) return;
    s_push(&st, root);
    while (!s_empty(&st)) {
        int cur = s_pop(&st);
        if (!tree[cur]) continue;
        printf("%c ", tree[cur]);
        int r = cur * 2 + 1, l = cur * 2;
        if (tree[r]) s_push(&st, r);
        if (tree[l]) s_push(&st, l);
    }
}

void inorder_iter(int root) {
    Stack st; s_init(&st);
    int cur = root;
    while (!s_empty(&st) || tree[cur]) {
        if (tree[cur]) {
            s_push(&st, cur);
            cur = cur * 2;
        }
        else {
            cur = s_pop(&st);
            printf("%c ", tree[cur]);
            cur = cur * 2 + 1;
        }
    }
}

void postorder_iter(int root) {
    Stack s1, s2; s_init(&s1); s_init(&s2);
    if (!tree[root]) return;
    s_push(&s1, root);
    while (!s_empty(&s1)) {
        int cur = s_pop(&s1);
        s_push(&s2, cur);
        if (tree[cur * 2]) s_push(&s1, cur * 2);
        if (tree[cur * 2 + 1]) s_push(&s1, cur * 2 + 1);
    }
    while (!s_empty(&s2)) {
        printf("%c ", tree[s_pop(&s2)]);
    }
}

int main() {
    char input[2048];
    fgets(input, sizeof(input), stdin);
    memset(tree, 0, sizeof(tree));
    parse(input);

    printf("pre-order: "); preorder_iter(1); printf("\n");
    printf("in-order: "); inorder_iter(1); printf("\n");
    printf("post-order: "); postorder_iter(1); printf("\n");
    return 0;
}