#ifndef SERVER_STRUCTURES_INT_BINARY_TREE_H
#define SERVER_STRUCTURES_INT_BINARY_TREE_H

#include "../defaults.h"

typedef struct Node_int {
  struct Node_int *left, *right;
  int key;
  void *value;
} Node_int;

typedef struct IBinary_tree {
  Node_int *head;
  int nb_elem;
  int8_t is_balance;
} IBinary_tree;

// Node_int *IBinary_tree_hash_node(int);
Node_int *IBinary_tree_compare_node(int, void *);
Node_int *IBinary_tree_create_node(int, void *);
Node_int *IBinary_tree_find_node(struct IBinary_tree *tree, int);
int8_t IBinary_tree_insert_node(struct IBinary_tree *tree, Node_int *);
int8_t IBinary_tree_remove_node(struct IBinary_tree *tree, Node_int *);
int8_t IBinary_tree_balance_tree(struct IBinary_tree *tree);

typedef struct Node_s {
  string key;
  string value;
  struct Node_s *left, *right;
} Node_s;

typedef struct Binary_tree {
  Node_int *head;
  int nb_elem;
  int8_t is_balance;
} Binary_tree;

// Node_int *Binary_tree_hash_node(int);
Node_int *Binary_tree_compare_node(int, void *);
Node_int *Binary_tree_create_node(int, void *);
Node_int *Binary_tree_find_node(struct Binary_tree *tree, int);
int8_t Binary_tree_insert_node(struct Binary_tree *tree, Node_int *);
int8_t Binary_tree_remove_node(struct Binary_tree *tree, Node_int *);
int8_t Binary_tree_balance_tree(struct Binary_tree *tree);

#endif // !SERVER_STRUCTURES_INT_BINARY_TREE_H
