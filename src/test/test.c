#include "../server/server.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define BUFFER_SIZE 8192

void send_file(int socket, const char *file_path, const char *content_type) {
    FILE *file = fopen(file_path, "rb");
    if (!file) {
        char error_response[] = "HTTP/1.1 404 Not Found\r\nContent-Length: 9\r\n\r\nNot Found";
        write(socket, error_response, strlen(error_response));
        return;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *file_content = malloc(file_size);
    if (!file_content) {
        fclose(file);
        char error_response[] = "HTTP/1.1 500 Internal Server Error\r\nContent-Length: 0\r\n\r\n";
        write(socket, error_response, strlen(error_response));
        return;
    }
    fread(file_content, 1, file_size, file);
    fclose(file);

    char header[BUFFER_SIZE];
    int header_len = snprintf(header, BUFFER_SIZE, "HTTP/1.1 200 OK\r\nContent-Type: %s\r\nContent-Length: %ld\r\n\r\n", content_type, file_size);

    write(socket, header, header_len);
    write(socket, file_content, file_size);

    free(file_content);
}

void launch(struct Server *server) {
  printf("--------SERVER WORKING--------\n");
  while (1) {
    char buffer[BUFFER_SIZE] = {0};
    int addr_len = sizeof(server->address);
    int new_socket = accept(server->sock, (struct sockaddr *)&server->address,
                            (socklen_t *)&addr_len);

    read(new_socket, buffer, BUFFER_SIZE - 1);
    
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");

    if (method && path) {
        printf("Request: %s %s\n", method, path);
        if (strcmp(path, "/") == 0) {
            send_file(new_socket, "response.html", "text/html");
        } else if (strcmp(path, "/img.jpg") == 0) {
            send_file(new_socket, "img.jpg", "image/jpeg");
        } else {
            char not_found[] = "HTTP/1.1 404 Not Found\r\nContent-Length: 9\r\n\r\nNot Found";
            write(new_socket, not_found, strlen(not_found));
        }
    }
    
    close(new_socket);
  }
}

//
// int main() {
//   struct Server server =
//       server_constructor(AF_INET, SOCK_STREAM, 0, INADDR_ANY, 3024, 10, launch);
//
//   server.launch(&server);
//
//   return 0;
// }
