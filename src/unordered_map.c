#include <stdio.h>
#include <stdlib.h>

typedef LINKED_LIST = 0
typedef BST_TREE = 0
typedef factor = 1

typedef struct Node{
    int key;
    int value;
    int type;
    int size;
    int Node *next;
    int Node *left;
    int Node *right;
} Node;

typedef struct HashMap {
    int capacity;
    int table_size;
    double factor;
    Node **table;
} HashMap;

HashMap create_hashmap() {
    HashMap hashmap = {16,16, factor, calloc(table_size, sizeof(Node*))};
    return hashmap;
}

int get_hash(int x, int m) {
    x = x % m;
    return x >= 0? x : x + m;
}

void get_items_bst(Node *node, Node **tail) {
    if (node == NULL) return NULL;
    
    bst_to_list_dfs(tree_node->left, tail);

    Node *new_node = malloc(sizeof(Node));
    new_node->key = node->key;
    new_node->value = node->value;
    
    (*tail)->next = new_node;
    *tail = new_node;
    get_items_bst(node->right, tail);
}

Node* get_items(HashMap *hashmap) {
    Node dummy = {0, 0, 0, 0, NULL, NULL, NULL};
    Node *tail = &dummy;
    
    for (int i = 0; i < hashmap->table_size; i++) {
        Node *cur = hashmap->table[i];
        
        if (cur == NULL) continue;

        if (cur->type == 0) { 
            while (cur != NULL) {
                Node *new_node = malloc(sizeof(Node));
                new_node->key = cur->key;
                new_node->value = cur->value;
                new_node->type = cur->type;
                new_node->size = cur->size;
                new_node->next = NULL;
                new_node->left = NULL;
                new_node->right = NULL;

                tail->next = new_node;
                tail = new_node;

                cur = cur->next;
            }
        }
        else {
            bst_to_list_dfs(cur, &tail);
        }
    }

    return dummy.next;
}



void resize(HashMap *hashmap) {
    int old_size = hashmap->table_size;
    int new_size = old_size * hashmap * factor;
    Node *items = get_items(hashmap);
    Node **new_table = calloc(new_size, sizeof(Node*));
    free(hashmap->table);
    hashmap->table = new_table;
    hashmap->table_size = new_size;
    hashmap->count = 0;

    Node *cur = items;
    while (cur != NULL) {
        int id = get_hash(cur->key, new_size);

        Node *new_node = malloc(sizeof(Node));
        new_node->key = cur->key;
        new_node->value = cur->value;
        
        new_node->next = hashmap->table[id];
        hashmap->table[id] = new_node;
        hashmap->count++;

        Node *temp = cur;
        cur = cur->next;
        free(temp); 
    }
    
    return ;
}