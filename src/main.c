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
    Node **table;
} HashMap;

HashMap create_hashmap(int count, int table_size, int factor) {
    HashMap hashmap = {count, table_size, factor, calloc(table_size, sizeof(Node*))};
    return hashmap;
}

int get_hash(int key, int table_size) {
    int id = key % table_size;
    if (id < 0) id += table_size;
    return id;
}

Node *get_items(HashMap *hashmap) {
    Node dummy = {0, 0, NULL};
    Node *tail = &dummy;

    for (int i = 0; i < hashmap->table_size; i++) {
        Node *cur = hashmap->table[i]; 
        
        while (cur != NULL) {
            Node *new_node = malloc(sizeof(Node));
            new_node->key = cur->key;
            new_node->value = cur->value;
            new_node->next = NULL;

            tail->next = new_node;
            tail = new_node;
            cur = cur->next;
        }
    }
    return dummy.next;
}

void resize(HashMap *hashmap) {
    int old_size = hashmap->table_size;
    int new_size = old_size * 2;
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


void put(HashMap *hashmap, int key, int value) {
    
    int id = get_hash(key, hashmap->table_size);

    Node *new_node = malloc(sizeof(Node));
    new_node->key = key;
    new_node->value = value;
    new_node->next = hashmap->table[id];
    hashmap->table[id] = new_node;
    
    hashmap->count++;
    if (hashmap->count > hashmap->table_size * hashmap->factor) {
        resize(hashmap);
    }
}

void print_hashmap(HashMap *hashmap) {
    for (int i = 0; i < hashmap->table_size; i++) {
        Node *cur = hashmap->table[i];
        printf("\n hash %d : ", i);
        while (cur != NULL) {
            printf("(%d, %d) ", cur->key, cur->value);
            cur = cur->next;
        }
    }
}

Node* get_value(HashMap *hashmap, int key) {
    int id = get_hash(key, hashmap->table_size);
    Node *cur = hashmap->table[id];
    if (cur == NULL) return NULL;
    if (cur -> type == BST_TREE) {
        while (cur != NULL) {
            if (cur->key == key) return cur;
            else if (cur->key > key) cur = cur->left;
            else cur = cur->right;
        }
        return NULL;
    }
    else{
        while (cur != NULL) {
            if (cur->key == key) return cur;
            cur = cur->next;
        }
        return NULL;
    }
    

}


int main(void) {
    HashMap hashmap = create_hashmap(0, 4, 1);
    printf("Hashmap created with size %d\n", hashmap.table_size);
    put(&hashmap, 10, 1);
    put(&hashmap, 20, 2);
    put(&hashmap, 30, 3);
    put(&hashmap, 40, 4);
    put(&hashmap, 50, 5);
    put(&hashmap, 60, 6);
    put(&hashmap, 70, 7);
    put(&hashmap, 80, 8);
    put(&hashmap, 90, 9);

    print_hashmap(&hashmap);

}
