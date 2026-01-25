#ifndef SERVER_SERVER_SERVER_LIST_H
#define SERVER_SERVER_SERVER_LIST_H

#include "../structures/binary_tree.h"
#include "server.h"
#include <stdint.h>

typedef struct {
  struct IBinary_tree *all_servers;
  struct IBinary_tree *running_servers;
} Server_list;

typedef enum {
  HTTP_SERVER,
  HTTPS_SERVER,
} SERVER_TYPE;

Server *get_server(SERVER_TYPE type);
void add_server(Server *server, SERVER_TYPE type);
void remove_server(SERVER_TYPE type);

int8_t run_server(SERVER_TYPE type);

void launch_list_server();

#endif // !SERVER_SERVER_SERVER_LIST_H
