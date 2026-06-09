#include <stdio.h>
#include <stdlib.h>

#define LINKED_LIST 0
#define BST_TREE 1

// 1. Tugun (Node) strukturasi
typedef struct Node {
    int key;
    int value;
    int type;           // LINKED_LIST yoki BST_TREE
    struct Node *next;  // Linked List uchun
    struct Node *left;  // BST uchun
    struct Node *right; // BST uchun
} Node;

// 2. HashMap strukturasi
typedef struct HashMap {
    int count;          // Elementlar soni
    int table_size;     // Jadval hajmi
    Node **table;       // Ko'rsatkichlar massivi
} HashMap;

// Funksiyalar prototiplari
void resize(HashMap *hashmap);
void put(HashMap *hashmap, int key, int value);

// 3. Yangi xesh-map yaratish
HashMap* create_hashmap() {
    HashMap *hashmap = (HashMap*)malloc(sizeof(HashMap));
    hashmap->count = 0;
    hashmap->table_size = 16; // Boshlang'ich hajm 16
    hashmap->table = (Node**)calloc(hashmap->table_size, sizeof(Node*));
    return hashmap;
}

// 4. Xesh indeksni hisoblash (Manfiy sonlarni ham to'g'ri hisoblaydi)
int get_hash(int key, int table_size) {
    int hash = key % table_size;
    return hash >= 0 ? hash : hash + table_size;
}

// 5. BST uchun rekursiv yordamchi DFS (In-order) funksiyasi
// Daraxt elementlarini vaqtinchalik ro'yxatning oxiriga (tail) ulab beradi
void bst_to_list_dfs(Node *tree_node, Node **tail_ref) {
    if (tree_node == NULL) return;

    // Chap tomonga o'tish
    bst_to_list_dfs(tree_node->left, tail_ref);

    // Yangi nusxa yaratish
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->key = tree_node->key;
    new_node->value = tree_node->value;
    new_node->type = LINKED_LIST; // Ro'yxat uchun tayyorlaymiz
    new_node->next = NULL;
    new_node->left = NULL;
    new_node->right = NULL;

    // Zanjir oxiriga ulash va tailni siljitish
    (*tail_ref)->next = new_node;
    *tail_ref = new_node;

    // O'ng tomonga o'tish
    bst_to_list_dfs(tree_node->right, tail_ref);
}

// 6. Xesh-jadvaldagi barcha elementlarni bitta tekis Linked List qilib yig'ish
Node* get_items(HashMap *hashmap) {
    Node dummy = {0, 0, LINKED_LIST, NULL, NULL, NULL};
    Node *tail = &dummy;

    for (int i = 0; i < hashmap->table_size; i++) {
        Node *cur = hashmap->table[i];
        if (cur == NULL) continue;

        if (cur->type == LINKED_LIST) {
            while (cur != NULL) {
                Node *new_node = (Node*)malloc(sizeof(Node));
                new_node->key = cur->key;
                new_node->value = cur->value;
                new_node->type = LINKED_LIST;
                new_node->next = NULL;
                new_node->left = NULL;
                new_node->right = NULL;

                tail->next = new_node;
                tail = new_node;

                cur = cur->next;
            }
        } else {
            // Agar BST bo'lsa DFS yordamida yig'amiz
            bst_to_list_dfs(cur, &tail);
        }
    }
    return dummy.next;
}

// 7. Butun xesh-jadvalni va undagi eski tugunlarni xotiradan tozalash (Resize uchun kerak)
void free_table_nodes(Node *node) {
    if (node == NULL) return;
    if (node->type == LINKED_LIST) {
        Node *temp;
        while (node != NULL) {
            temp = node;
            node = node->next;
            free(temp);
        }
    } else {
        // BST bo'lsa rekursiv tozalash
        free_table_nodes(node->left);
        free_table_nodes(node->right);
        free(node);
    }
}

// 8. BST ga element qo'shish va agar kalit bor bo'lsa qiymatini yangilash
Node* insert_into_bst(Node *root, int key, int value, int *is_new_node) {
    if (root == NULL) {
        Node *new_node = (Node*)malloc(sizeof(Node));
        new_node->key = key;
        new_node->value = value;
        new_node->type = BST_TREE;
        new_node->next = NULL;
        new_node->left = NULL;
        new_node->right = NULL;
        *is_new_node = 1; // Yangi tugun qo'shildi
        return new_node;
    }

    if (key == root->key) {
        root->value = value; // Mavjud kalit, qiymat yangilandi
        *is_new_node = 0;
    } else if (key < root->key) {
        root->left = insert_into_bst(root->left, key, value, is_new_node);
    } else {
        root->right = insert_into_bst(root->right, key, value, is_new_node);
    }
    return root;
}

// 9. Linked List zanjirini BST ga o'girish (Treeify)
void treeify(HashMap *hashmap, int id) {
    Node *head = hashmap->table[id];
    Node *root = NULL;
    int dummy_flag;

    Node *cur = head;
    while (cur != NULL) {
        root = insert_into_bst(root, cur->key, cur->value, &dummy_flag);
        Node *temp = cur;
        cur = cur->next;
        free(temp); // Eski Linked List elementlarini o'chirib boramiz
    }

    if (root != NULL) {
        root->type = BST_TREE;
        hashmap->table[id] = root;
    }
}

// 10. Resize - jadval o'lchamini 2 barobar oshirish
void resize(HashMap *hashmap) {
    int old_size = hashmap->table_size;
    int new_size = old_size * 2;
    printf("\n>>> RE-SIZING: Table size %d dan %d ga oshirildi. <<<\n\n", old_size, new_size);

    // Hamma elementlarni bitta tekis list qilib yig'amiz
    Node *allItems = get_items(hashmap);

    // Eski massiv elementlarini tozalaymiz
    for (int i = 0; i < old_size; i++) {
        free_table_nodes(hashmap->table[i]);
    }
    free(hashmap->table);

    // Yangi massivni ajratamiz
    hashmap->table_size = new_size;
    hashmap->table = (Node**)calloc(new_size, sizeof(Node*));
    hashmap->count = 0; // put() funksiyasi o'zi qaytadan sanaydi

    // Hamma elementlarni yangi mapga qayta joylaymiz
    Node *cur = allItems;
    while (cur != NULL) {
        put(hashmap, cur->key, cur->value);
        Node *temp = cur;
        cur = cur->next;
        free(temp); // Vaqtinchalik get_items ro'yxatini tozalaymiz
    }
}

// 11. Element qo'shish (put)
void put(HashMap *hashmap, int key, int value) {
    int id = get_hash(key, hashmap->table_size);
    Node *root = hashmap->table[id];

    // Bo'sh joy bo'lsa
    if (root == NULL) {
        Node *new_node = (Node*)malloc(sizeof(Node));
        new_node->key = key;
        new_node->value = value;
        new_node->type = LINKED_LIST;
        new_node->next = NULL;
        new_node->left = NULL;
        new_node->right = NULL;
        hashmap->table[id] = new_node;
        hashmap->count++;
        
        // Elementlar soni jadval o'lchamiga yetsa -> Resize
        if (hashmap->count == hashmap->table_size) {
            resize(hashmap);
        }
        return;To'liq qilib yozib ber.

        1. LINKEDLIST -> BST bo'lsin agar itemlar soni 8 dan oshsa
        
        2. table size 2x oshib borsin agar elementlar-sone == tables-size bo'lsa
        
        3. Delete ishlasin (deleteda BST->LINKEDLIST) shart emas (yoki osoni tanla)
        
        
        
        int count = 1;
        while (cur != NULL) {
            if (cur->key == key) {
                cur->value = value; // Qiymatni yangilash
                return;
            }
            if (cur->next == NULL) break;
            cur = cur->next;
            count++;
        }
        
        // Ro'yxat oxiriga yangi element ulaymiz
        Node *new_node = (Node*)malloc(sizeof(Node));
        new_node->key = key;
        new_node->value = value;
        new_node->type = LINKED_LIST;
        new_node->next = NULL;
        new_node->left = NULL;
        new_node->right = NULL;
        cur->next = new_node;
        
        hashmap->count++;
        count++;

        // ITEMLAR SONI 8 DAN OSHSA -> BST GA KO'CHIRAMIZ
        if (count > 8) {
            treeify(hashmap, id);
        }
    } 
    // Agar allaqachon BST bo'lsa
    else {
        int is_new = 0;
        hashmap->table[id] = insert_into_bst(root, key, value, &is_new);
        if (is_new) {
            hashmap->count++;
        }
    }

    // Elementlar soni jadval o'lchamiga yetsa -> Resize
    if (hashmap->count == hashmap->table_size) {
        resize(hashmap);
    }
}

// 12. Qiymatni qidirib olish (get)
int get(HashMap *hashmap, int key, int *found) {
    int id = get_hash(key, hashmap->table_size);
    Node *cur = hashmap->table[id];

    if (cur == NULL) {
        *found = 0;
        return -1;
    }

    if (cur->type == BST_TREE) {
        while (cur != NULL) {
            if (cur->key == key) {
                *found = 1;
                return cur->value;
            }
            cur = (key < cur->key) ? cur->left : cur->right;
        }
    } else {
        while (cur != NULL) {
            if (cur->key == key) {
                *found = 1;
                return cur->value;
            }
            cur = cur->next;
        }
    }
    *found = 0;
    return -1;
}

// 13. BST dan tugun o'chirish uchun yordamchi rekursiv funksiya
Node* delete_from_bst(Node *root, int key, int *deleted) {
    if (root == NULL) return NULL;

    if (key < root->key) {
        root->left = delete_from_bst(root->left, key, deleted);
    } else if (key > root->key) {
        root->right = delete_from_bst(root->right, key, deleted);
    } else {
        // Kalit topildi!
        *deleted = 1;

        // 1-holat: Farzandi bo'lmasa yoki 1 ta bo'lsa
        if (root->left == NULL) {
            Node *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node *temp = root->left;
            free(root);
            return temp;
        }

        // 2-holat: Ikkita farzandi bo'lsa (O'ng daraxtning eng kichigini topamiz)
        Node *temp = root->right;
        while (temp && temp->left != NULL) {
            temp = temp->left;
        }

        root->key = temp->key;
        root->value = temp->value;
        int dummy_deleted = 0;
        root->right = delete_from_bst(root->right, temp->key, &dummy_deleted);
    }
    return root;
}

// 14. DELETE - Elementni o'chirish funksiyasi
void delete_item(HashMap *hashmap, int key) {
    int id = get_hash(key, hashmap->table_size);
    Node *root = hashmap->table[id];

    if (root == NULL) return;

    // A) Agar yacheykada BST bo'lsa
    if (root->type == BST_TREE) {
        int deleted = 0;
        hashmap->table[id] = delete_from_bst(root, key, &deleted);
        if (deleted) {
            hashmap->count--;
        }
    } 
    // B) Agar yacheykada Linked List bo'lsa
    else {
        Node *cur = root;
        Node *prev = NULL;

        while (cur != NULL) {
            if (cur->key == key) {
                if (prev == NULL) {
                    // Boshi o'chayotgan bo'lsa
                    hashmap->table[id] = cur->next;
                } else {
                    prev->next = cur->next;
                }
                free(cur);
                hashmap->count--;
                return;
            }
            prev = cur;
            cur = cur->next;
        }
    }
}

// Dasturni sinab ko'rish uchun Main funksiya
int main() {
    HashMap *map = create_hashmap();
    int found = 0;

    // 1. Bir xil xeshga tushadigan ko'p element qo'shamiz (To'qnashuv hosil qilish)
    // 0, 16, 32, 48, 64, 80, 96, 112, 128 - bularning xeshi 16 ga bo'lganda 0 bo'ladi
    printf("--- 0-indeksga 9 ta element qo'shamiz (8 tadan oshgani uchun BST ga o'tishi kerak) ---\n");
    for (int i = 0; i < 9; i++) {
        put(map, i * 16, 100 + i);
    }
    
    // Turi tekshiriladi
    if (map->table[0] != NULL && map->table[0]->type == BST_TREE) {
        printf("Muvaffaqiyatli: 0-indeksdagi elementlar soni 8 dan oshgani uchun BST ga o'tdi!\n\n");
    }

    // 2. Map elementlari sonini ko'paytirib resize() ni tekshiramiz
    printf("--- Mapga ko'plab boshqa elementlar qo'shamiz (Resize tekshiruvi) ---\n");
    // Hozir elementlar soni 9 ta, table_size esa 16 ta. Yana 7 ta qo'shsak, count==table_size bo'ladi.
    for (int i = 1; i <= 7; i++) {
        put(map, i, 500 + i);
    }

    // 3. Qidiruvni tekshirish
    int val = get(map, 32, &found);
    if (found) printf("Qidiruv: Kalit 32 ning qiymati = %d\n", val);

    // 4. Delete amalini tekshirish
    printf("\n--- Kalit 32 ni o'chiramiz ---\n");
    delete_item(map, 32);
    
    get(map, 32, &found);
    if (!found) {
        printf("Muvaffaqiyatli: Kalit 32 o'chirildi va qayta topilmadi.\n");
    }

    return 0;
}