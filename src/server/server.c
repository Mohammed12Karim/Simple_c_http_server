
#include "server.h"
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

struct Server server_constructor(int domain, int service, int protocol,
                                 u_long interface, int port, int backlog,
                                 void (*launch)(struct Server *server)) {
  struct Server server;
  server.domain = domain;
  server.service = service;
  server.protocol = protocol;
  server.interface = interface;
  server.port = port;
  server.backlog = backlog;

  server.address.sin_family = domain;
  server.address.sin_port = htons(port);
  server.address.sin_addr.s_addr = htonl(interface);

  server.sock = socket(domain, service, protocol);

  if (server.sock < 0) {
    perror("\033[31mfailed to create socket...!\n\033[0m");
    exit(EXIT_FAILURE);
  }
  if ((bind(server.sock, (struct sockaddr *)&server.address,
            sizeof(server.address))) < 0) {
    perror("\033[31mfailed to bind socket...!\n\033[0m");
    exit(EXIT_FAILURE);
  }
  if ((listen(server.sock, server.backlog)) < 0) {
    perror("\033[31mfailed to start listen...!\n\033[0m");
    exit(EXIT_FAILURE);
  }
  server.launch = launch;

  return server;
}

void destroy_server(struct Server *server) {
  if (!server) {
    perror("server is already closed\n");
    return;
  }
  close(server->sock);
}
