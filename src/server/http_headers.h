#ifndef SERVER_SERVER_HTTP_HEADERS_H
#define SERVER_SERVER_HTTP_HEADERS_H

#include <stddef.h>

struct http_header {
  char *key, value;
};

struct headers {};

struct http_header *read_http_header_block(char *header_start);

struct http_header *get_http_header(struct headers *headers, char *key,
                                    size_t key_size);
struct http_header *pop_http_header(struct headers *headers, char *key,
                                    size_t key_size);

char *write_http_header_block(struct http_header **headers, size_t size);

#endif // !SERVER_SERVER_HTTP_HEADERS_H
