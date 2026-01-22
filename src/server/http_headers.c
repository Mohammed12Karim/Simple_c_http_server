#include "http_headers.h"
#include <stdlib.h>

/*
 * Private Declaratiosn:
 */

int8_t compare_http_header_node(struct http_header_ *header,
                                struct http_header_ *other);
int8_t compare_invalid_http_header_node(struct invalid_http_header_ *header,
                                        struct invalid_http_header_ *other);

struct http_header_ *create_http_header_node(string key, string value);
struct invalid_http_header_ *create_invalid_http_header_node(string key,
                                                             string value);

void clear_http_header_(struct http_header_ *header);
void clear_invalid_http_header_(struct invalid_http_header_ *header);

/*
 * Public Definitios:
 */

struct http_headers *read_http_header_block(const char *header_start,
                                            size_t *header_length, size_t size);
struct http_header_ *read_http_header_line(const char *header_line_start,
                                           size_t *header_line_length);

char *http_header_block_into_str(const struct http_headers *headers,
                                 size_t size);

struct http_header_ *get_http_header(const struct http_headers *headers,
                                     const string key);
struct http_header_ *pop_http_header(const struct http_headers *headers,
                                     const string key);

void clear_http_headers(struct http_headers *headers) {
  clear_http_header_(headers->headers);
  clear_invalid_http_header_(headers->invalid_headers);
  free(headers);
}

/*
 * Private Definitios:
 */

void clear_http_header_(struct http_header_ *header) {
  if (!header) {
    return;
  }
  struct http_header_ *left = header->left, *right = header->right;
  clean_string(header->value);
  free(header);
  clear_http_header_(left);
  clear_http_header_(right);
}
void clear_invalid_http_header_(struct invalid_http_header_ *header) {
  if (!header) {
    return;
  }
  struct invalid_http_header_ *left = header->left, *right = header->right;
  clean_string(header->key);
  clean_string(header->value);
  free(header);
  clear_invalid_http_header_(left);
  clear_invalid_http_header_(right);
}
