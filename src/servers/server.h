#ifndef SERVER_SERVER_H
#define SERVER_SERVER_H

#include "http_methods.h"
#include "request.h"
#include "response.h"
#include "uri_.h"

#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>

struct URI_MAP_ATTR {
  HTTP_METHODS method;
  string regex;
};

struct uri_node {
  URI *uri;
  struct uri_node *next;
  struct URI_MAP_ATTR *attr;
  Response_Result *(*handler)(struct Request *request);
};

struct URI_list {
  struct uri_node *head;
};

typedef struct Server {
  int domain;
  int service;
  int protocol;
  u_long interface;
  int port;
  int backlog;
  struct sockaddr_in address;
  int sock;
  struct URI_list server_uri;
  void *(*launch)(struct Server *server);
} Server;

struct Server server_constructor(int domain, int service, int protocol,
                                 u_long interface, int port, int backlog,
                                 void *(*launch)(struct Server *server));

void destroy_server(struct Server *server);

int8_t server_transfer_server_uri(struct Server *dest, struct Server *src,
                                  URI *uri);
int8_t server_transfer_all_server_uri(struct Server *dest, struct Server *src);

int8_t compare_regex(string r1, string r2);

#endif
