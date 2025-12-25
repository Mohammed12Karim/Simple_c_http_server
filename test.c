#include "server.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define BUFFER_SIZE 3000
#define RESPOSE_MAX_SIZE 10000
static char *response;

void launch(struct Server *server) {
  printf("--------WORKING--------\n");
	int res_l = strlen(response);
	printf("%.*s", res_l, response);
  while (1) {

    char buffer[BUFFER_SIZE];
    int addr_len = sizeof(server->address);
    int new_socket = accept(server->sock, (struct sockaddr *)&server->address,
                            (socklen_t *)&addr_len);

    read(new_socket, buffer, BUFFER_SIZE);
    printf("%.*s\n", BUFFER_SIZE, buffer);
    write(new_socket, response, strlen(response));
    close(new_socket);
  }
}

int main() {
  FILE *response_file = fopen("response.html", "r");
  if (!response_file) {
    perror("failed to open response.html\n");
    exit(1);
  }

  response = (char *)malloc(RESPOSE_MAX_SIZE);
  memset(response, 0, RESPOSE_MAX_SIZE);

  if (!response) {
    perror("Insuffisent memory!!\n");
    exit(1);
  }

	char* line;
	size_t line_l;

  while (getline(&line,&line_l,response_file) != -1){
		strcat(response, line);
  }

  struct Server server =
      server_constructor(AF_INET, SOCK_STREAM, 0, INADDR_ANY, 3024, 10, launch);

  server.launch(&server);
}
