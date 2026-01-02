#ifndef SERVER_STRUCTURES_BINARY_TREE_H
#define SERVER_STRUCTURES_BINARY_TREE_H

#include <stdint.h>
#define NODE(key_t, value_t)                                                   \
  struct Node_##key_t {                                                        \
    Node_##key_t *left, *right;                                                \
    key_t key;                                                                 \
    value_t value;                                                             \
  }

struct Node {
  struct Node *left, *right;
  void *key;
  void *value;
};

typedef struct Binary_tree {
  Node *head;

  int8_t is_balance;

  int8_t (*compare_node)(Node *);
  int8_t (*insert_node)(Node *);
  int8_t (*remove_node)(Node *);
  int8_t (*balance_tree)(void);

} Binary_tree;

#endif // !SERVER_STRUCTURES_BINARY_TREE_H
