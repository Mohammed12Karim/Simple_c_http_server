#include "request.h"
#include "../arena/arena.h"

#include <ctype.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REQUEST_MAX_LENGTH Mib(10)
#define REQUEST_LINE_MAX_LENGTH Kib(10)
#define REQUEST_HEADER_FIELD_MAX_LENGTH Kib(4)
#define METHOD_MAX_LENGTH 32
#define URI_MAX_LENGTH Kib(8)
#define HTTP_VERSION_MAX_LENGTH 20

/*
  Private Methods:
 */

void skip_spaces(char *str, size_t size, size_t *x);
u64 __request__read_line(char *str);

int8_t __request_parse_request_line(struct Request *request, char *request_line,
                                    size_t size);
REQUEST_LINE_ERROR
__request_get_request_method(struct Request *request, char *method,
                             const size_t size);

HTTP_METHODS __request_check_method_is_valid(char *method, size_t size);

REQUEST_LINE_ERROR
__request_check_request_uri(struct Request *request, char *uri, size_t size);

void __request_read_request_header_field(struct Request *request, char *line,
                                         size_t size);

void __request_read_request_body(struct Request *request, char *body,
                                 size_t size);

/*
 * Public Functions:
 */

struct Request *parse_request(char *str_request, size_t size) {
  struct Request *request = (struct Request *)malloc(sizeof(struct Request));
  mem_arena *arena = arena_create(Mib(15));
  char *line = NULL;
  size_t line_len = REQUEST_LINE_MAX_LENGTH;
  size_t i = 0;
  line = calloc(1, line_len);

  while (str_request[i] != '\n' && i <= REQUEST_LINE_MAX_LENGTH) {
    line[i] = str_request[i];
    i++;
  }

  line_len = i;
  __request_parse_request_line(request, line, line_len);

  char *header_field_line = str_request + i;

  u64 header_field_length = 0;

  while ((header_field_length = __request__read_line(str_request)) <= 0) {
    __request_read_request_header_field(request, str_request, i);
  }
  if (header_field_length == -1) {
    perror("header field is too long\n");
    request->error = -2;
    return request;
  }
  __request_read_request_body(request, str_request + i, 0);

  return request;
}

/*
  Private Methods Definitions:
 */

HTTP_METHODS __request_check_method_is_valid(char *method, size_t size) {
  if (strncmp(method, "GET", Min(3, size)) == 0) {
    return GET_METHOD;
  }
  if (strncmp(method, "POST", Min(4, size)) == 0) {
    return POST_METHOD;
  }
  if (strncmp(method, "PUT", Min(3, size)) == 0) {
    return PUT_METHOD;
  }
  if (strncmp(method, "PATCH", Min(5, size)) == 0) {
    return PATCH_METHOD;
  }
  if (strncmp(method, "DELETE", Min(6, size)) == 0) {
    return DELETE_METHOD;
  }
  if (strncmp(method, "CONNECT", Min(6, size)) == 0) {
    return CONNECT_METHOD;
  }
  if (strncmp(method, "OPTIONS", Min(6, size)) == 0) {
    return OPTIONS_METHOD;
  }
  if (strncmp(method, "CONNECT", Min(6, size)) == 0) {
    return CONNECT_METHOD;
  }

  return UNDEFINED_METHOD;
}

REQUEST_LINE_ERROR
__request_get_request_method(struct Request *request, char *method,
                             const size_t size) {

  for (size_t i = 0; i < size; i++) {
    if (isalpha(method[i]) == 0) {
      return UNSUPPORTED_METHOD_CHARACTER;
    } else if (method[i] != toupper(method[i])) {
      return LOWER_CASE_METHOD_CHARACTER;
    }
  }

  request->method = __request_check_method_is_valid(method, size);

  if (request->method == UNDEFINED_METHOD ||
      request->method == UNSUPPORTED_METHOD) {
    return UNSUPPORTED_METHOD_CHARACTER;
  }
  return REQUEST_LINE_METHOD_IS_VALID;
}

REQUEST_LINE_ERROR
__request_check_request_uri(struct Request *request, char *uri, size_t size) {

  FILE *file = fopen(uri, "r");

  if (!file)

    return -1;

  return REQUEST_LINE_URI_IS_VALID;
}

u64 __request__read_line(char *str) {
  u64 i = 0;
  while (i < REQUEST_HEADER_FIELD_MAX_LENGTH && str[i] != '\n') {
    (i)++;
  }
  if (i >= REQUEST_HEADER_FIELD_MAX_LENGTH) {
    return -1;
  }
  return i;
}

void skip_spaces(char *str, size_t size, size_t *x) {
  while ((str[*x] == ' ' || str[*x] == '\t') && *x < size) {
    (*x)++;
  }
}

int8_t __request_parse_request_line(struct Request *request, char *request_line,
                                    size_t size) {

  if (size > REQUEST_LINE_MAX_LENGTH) {
    perror("the request's request line is too long!\n");
    return -1;
  }

  size_t i = 0;

  char *method = (char *)malloc(METHOD_MAX_LENGTH);
  size_t method_len = METHOD_MAX_LENGTH;

  skip_spaces(request_line, size, &i);

  while (request_line[i] != ' ' && i < METHOD_MAX_LENGTH) {
    method[i] = request_line[i];

    i++;
  }

  method_len = strlen(method);
  if (method_len > METHOD_MAX_LENGTH) {
    perror("method is too long\n");
    return -1;
  }

  int method_state = __request_get_request_method(request, method, method_len);

  switch (method_state) {
  case UNSUPPORTED_METHOD_CHARACTER:
    perror("unsupported method character\n");
    break;
  case LOWER_CASE_METHOD_CHARACTER:
    perror("lower case character in method\n");
    break;
  }

  char *uri = (char *)calloc(1, URI_MAX_LENGTH);
  size_t uri_len = URI_MAX_LENGTH;

  // char request_line_formated_str [30];
  // snprintf(request_line_formated_str, 30, "%%.%lds", URI_MAX_LENGTH);
  // char uri_line_formated_str [30];
  // snprintf(uri_line_formated_str, 30, "%%.%lds", URI_MAX_LENGTH);
  //
  while (request_line[i] != ' ' && i < URI_MAX_LENGTH) {
  }

  // if (sscanf(request_line, "%" STR(URI_MAX_LENGTH) "s", uri) < 1) {
  //   perror("couldn't read uri from request \n");
  //   return -1;
  // }

  uri_len = strlen(uri);
  __request_check_request_uri(request, uri, uri_len);

  request->uri = uri;

  char *http_version_s = (char *)calloc(1, HTTP_VERSION_MAX_LENGTH);
  size_t http_version_len = HTTP_VERSION_MAX_LENGTH;

  if (sscanf(request_line, "%s", http_version_s) < 1) {
    perror("couldn't read http version from request \n");
    return -1;
  }

  http_version_len = strlen(http_version_s);
  char *version;
  version = strchr(http_version_s, '/');
  version++;

  return 0;
}

void __request_read_request_header_field(struct Request *request, char *line,
                                         size_t size) {}

void __request_read_request_body(struct Request *request, char *body,
                                 size_t size) {}
