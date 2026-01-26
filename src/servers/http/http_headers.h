#ifndef SERVER_SERVER_HTTP_HEADERS_H
#define SERVER_SERVER_HTTP_HEADERS_H

#include "../../defaults.h"

#include <stddef.h>

#define HTTP_HEADER_NAME_MAX_LENGTH 50
#define HTTP_HEADER_FIELD_MAX_LENGTH Kib(4)
#define HTTP_HEADER_FIELD_VALUE_MAX_LENGTH (Kib(4) - 50)

/*
 * the header node of the tree:
 * key: a hashed version of the header-field name
 * value the value of the field
 */
struct http_header_ {
  u32 key;
  string value;
  struct http_header_ *left, *right;
};

struct invalid_http_header_ {
  string key;
  string value;
  struct invalid_http_header_ *left, *right;
};

/*
 * binary search tree with hashes of headers as keys?
 */
struct http_headers {
  struct http_header_ *headers;
  struct invalid_http_header_ *invalid_headers;
  u16 nb_headers;
  u8 is_balanced;
};

/*
 * read header block starting from header_start up until size bytes maximum then
 * set header_length to actual header block
 * @param:
 *  header_start: start of header block. Not Null
 *
 */
struct http_headers *read_http_header_block(const char *header_start,
                                            size_t *header_length,
                                            const size_t size);

struct http_header_ *read_http_header_line(const char *header_line_start,
                                           size_t *header_line_length);

char *http_header_block_into_str(const struct http_headers *headers,
                                 size_t size);

struct http_header_ *get_http_header(const struct http_headers *headers,
                                     const string key);

struct http_header_ *pop_http_header(const struct http_headers *headers,
                                     const string key);

/*
 * destroy headers and clean it's memory
 */
void clear_http_headers(struct http_headers *headers);

#endif // !SERVER_SERVER_HTTP_HEADERS_H
