#include "server_list.h"
#include "server.h"
#include <pthread.h>
#include <stddef.h>

/*
 * Private declarations:
 */

struct server_thread_node {
  pthread_t thread;
  SERVER_TYPE type;
};

void launch_server_node(Node_int *server_node, pthread_t *threads,
                        size_t thead_size, size_t index);

/*
 * Public Definitions:
 */

Server_list server_list_ = {};

Server *get_server(SERVER_TYPE type) {
  Node_int *node = IBinary_tree_find_node(server_list_.all_servers, type);
  if (!node || !node->value) {
    return NULL;
  }
  return node->value;
}
void add_server(Server *server, SERVER_TYPE type) {
  Node_int *node = IBinary_tree_create_node(type, server);
  IBinary_tree_insert_node(server_list_.all_servers, node);
}

void remove_server(SERVER_TYPE type) {
  Node_int *node = IBinary_tree_find_node(server_list_.all_servers, type);
  if (!node || !node->value) {
    return;
  }
  IBinary_tree_remove_node(server_list_.all_servers, node);
}

void launch_list_server() {
  if (!server_list_.all_servers) {
    return;
  }
}

/*
 * Private Definitions:
 */

void launch_server_node(Node_int *server_node, pthread_t *threads,
                        size_t thead_size, size_t index) {
  if (!server_node) {
    return;
  }
  pthread_t thread;
  void *(*launched_func)(void *) =
      (void *(*)(void *))(((Server *)server_node->value)->launch);

  pthread_create(&thread, NULL, launched_func, ((Server *)server_node->value));

  return;
}
