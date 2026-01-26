#ifndef SERVER_SERVER_H
#define SERVER_SERVER_H

#include "http/http_methods.h"
#include "http/request.h"
#include "http/response.h"
#include "http/uri_.h"

#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>

typedef struct Server {
  int domain;
  int service;
  int protocol;
  u_long interface;
  int port;
  int backlog;
  struct sockaddr_in address;
  int sock;
  void *(*launch)(struct Server *server);
} Server;

struct Server server_constructor(int domain, int service, int protocol,
                                 u_long interface, int port, int backlog,
                                 void *(*launch)(struct Server *server));

void destroy_server(struct Server *server);


int8_t compare_regex(string r1, string r2);

#endif
