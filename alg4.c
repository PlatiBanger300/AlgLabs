#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int value;
    unsigned int priority;
    struct Node* left;
    struct Node* right;
} Node;

Node* make_node(int val) {
    Node* n = (Node*) malloc(sizeof(Node));
    if (n == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    n->value = val;
    n->priority = (unsigned int) rand();
    n->left = NULL;
    n->right = NULL;
    return n;
}

Node* rotate_right(Node* y) {
    Node* x = y->left;
    Node* t = x->right;
    x->right = y;
    y->left = t;
    return x;
}

Node* rotate_left(Node* x) {
    Node* y = x->right;
    Node* t = y->left;
    y->left = x;
    x->right = t;
    return y;
}

Node* insert(Node* root, int val) {
    if (root == NULL) return make_node(val);
    if (val < root->value) {
        root->left = insert(root->left, val);
        if (root->left != NULL && root->left->priority > root->priority)
            root = rotate_right(root);
    } else {
        root->right = insert(root->right, val);
        if (root->right != NULL && root->right->priority > root->priority)
            root = rotate_left(root);
    }
    return root;
}

void free_tree(Node** root) {
    if (root == NULL || *root == NULL) return;
    free_tree(&((*root)->left));
    free_tree(&((*root)->right));
    free(*root);
    *root = NULL;
}

#define INIT_QUEUE 128

int* count_leaves(Node* root, int* out_len) {
    if (out_len == NULL) return NULL;
    *out_len = 0;
    if (root == NULL) return NULL;

    int cap = INIT_QUEUE;
    Node** queue = (Node**) malloc(cap * sizeof(Node*));
    int* levels = (int*) malloc(cap * sizeof(int));
    if (queue == NULL || levels == NULL) return NULL;

    int head = 0;
    int tail = 0;

    queue[tail] = root;
    levels[tail] = 0;
    tail++;

    int leaves_cap = 16;
    int* leaves = (int*) calloc(leaves_cap, sizeof(int));

    while (head < tail) {
        Node* cur = queue[head];
        int lvl = levels[head];
        head++;

        if (lvl >= leaves_cap) {
            int new_cap = leaves_cap * 2;
            while (lvl >= new_cap) new_cap *= 2;
            int* new_leaves = (int*) realloc(leaves, new_cap * sizeof(int));
            for (int i = leaves_cap; i < new_cap; i++) new_leaves[i] = 0;
            leaves = new_leaves;
            leaves_cap = new_cap;
        }

        if (cur->left == NULL && cur->right == NULL) leaves[lvl]++;

        if (cur->left != NULL) {
            if (tail >= cap) {
                int newcap = cap * 2;
                queue = (Node**) realloc(queue, newcap * sizeof(Node*));
                levels = (int*) realloc(levels, newcap * sizeof(int));
                cap = newcap;
            }
            queue[tail] = cur->left;
            levels[tail] = lvl + 1;
            tail++;
        }

        if (cur->right != NULL) {
            if (tail >= cap) {
                int newcap = cap * 2;
                queue = (Node**) realloc(queue, newcap * sizeof(Node*));
                levels = (int*) realloc(levels, newcap * sizeof(int));
                cap = newcap;
            }
            queue[tail] = cur->right;
            levels[tail] = lvl + 1;
            tail++;
        }
    }

    int last = 0;
    for (int i = 0; i < leaves_cap; i++) if (leaves[i] != 0) last = i;
    *out_len = last + 1;

    int* final_leaves = (int*) malloc((*out_len) * sizeof(int));
    for (int i = 0; i < *out_len; i++) final_leaves[i] = leaves[i];

    free(leaves);
    free(queue);
    free(levels);

    return final_leaves;
}

void print_inorder(Node* root) {
    if (root == NULL) return;
    print_inorder(root->left);
    printf("%d(%u) ", root->value, root->priority);
    print_inorder(root->right);
}

//рисовалки 
#define true 1
#define false 0

struct Trunk {
    struct Trunk* prev;
    char* str;
};

void showTrunks(struct Trunk* p) {
    if (!p) return;
    showTrunks(p->prev);
    printf("%s", p->str);
}

void printTree(Node* root, struct Trunk* prev, int isLeft) {
    if (!root) return;

    char* prev_str = "     ";
    struct Trunk* trunk = (struct Trunk*) malloc(sizeof(struct Trunk));
    trunk->prev = prev;
    trunk->str = prev_str;

    printTree(root->right, trunk, true);

    if (!prev) trunk->str = "-----";
    else if (isLeft) {
        trunk->str = ".----";
        prev_str = "    |";
    } else {
        trunk->str = "`----";
        prev->str = prev_str;
    }

    showTrunks(trunk);
    printf(" %d\n", root->value);

    if (prev) prev->str = prev_str;
    trunk->str = "    |";

    printTree(root->left, trunk, false);
    free(trunk);
}
// ..

int main(void) {
    srand((unsigned int) time(NULL));
    Node* root = NULL;

    char file[256];
    printf("Введите имя файла: ");
    if (scanf("%255s", file) != 1) return 1;

    FILE* f = fopen(file, "r");
    if (f == NULL) { printf("Ошибка при открытии файла\n"); return 1; }

    int val;
    int count = 0;
    while (fscanf(f, "%d", &val) == 1) {
        root = insert(root, val);
        count++;
    }
    fclose(f);

    if (count == 0) { free_tree(&root); return 0; }

    printf("Обход дерева: ");
    print_inorder(root);
    printf("\n\nСтруктура дерева:\n");
    printTree(root, NULL, 0);

    int levels = 0;
    int* leaves = count_leaves(root, &levels);
    if (leaves == NULL) { free_tree(&root); return 1; }

    printf("\nЛистья на каждом уровне:\n");
    for (int i = 0; i < levels; i++) printf("Уровень %d: %d\n", i, leaves[i]);

    free(leaves);
    free_tree(&root);

    return 0;
}