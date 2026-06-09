#include <stdio.h>
#include <stdlib.h>

#define LINKED_LIST = 0
#define BST_TREE = 1

typedef struct Node {
    int key;
    int value;
    struct Node *next;
    struct Node *left;
    struct Node *right;
    int type;
} Node;

typedef struct HashMap {
    int count;
    int table_size;
    int factor;
}
