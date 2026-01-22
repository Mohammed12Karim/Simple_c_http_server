#include "request.h"
#include "http_headers.h"
#include "http_methods.h"
#include "http_version.h"
#include "uri_.h"

#include <bits/pthreadtypes.h>
#include <ctype.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REQUEST_MAX_LENGTH Mib(10)
#define REQUEST_LINE_MAX_LENGTH Kib(10)
#define REQUEST_BODY_MAX_LENGTH Mib(9)
#define METHOD_MAX_LENGTH 32
#define URI_MAX_LENGTH Kib(8)
#define HTTP_VERSION_MAX_LENGTH 9

/*
  Private Methods:
 */

void skip_spaces(const char *str, size_t size, size_t *x);
u64 __request__read_line(char *str);

int8_t __request_check_http_version_support(float http_vers);

static void *__request_read_http_header_block(void *arg);

void *__request_parse_request_line(void *arg);
REQUEST_ERROR
__request_get_request_method(struct Request *request, char *method,
                             const size_t size);

HTTP_METHODS __request_check_method_is_valid(char *method, size_t size);

REQUEST_ERROR
__request_check_request_uri(struct Request *request, char *uri, size_t size);

void __request_read_request_header_field(struct Request *request, char *line,
                                         size_t size);

void __request_read_request_body(struct Request *request,
                                 const char *str_request, size_t start,
                                 size_t size);

struct __request_thread_arguments {
  Request *request;
  const char *start;
  const size_t length;
};

struct __request_header_field_arguments {
  const char *header_field_start;
  size_t *header_field_length;
  const size_t header_fields_max_length;
};

/*
 * Public Functions:
 */

// TODO: fix this later
struct Request_Result *request_construct(const char *request_str,
                                         const size_t size) {

  if (!request_str || size <= 0) {
    return NULL;
  }

  struct Request_Result *result = calloc(1, sizeof(struct Request_Result));
  Request *request = (struct Request *)calloc(1, sizeof(struct Request));
  result->request = request;

  const char *request_line = request_str;
  size_t request_line_len = 0;
  size_t index = 0;
  pthread_t request_line_thread;

  while (request_str[index] != '\n' && index <= REQUEST_LINE_MAX_LENGTH) {
    index++;
  }
  request_line_len = index;
  // skip '\n'
  index++;
  struct __request_thread_arguments request_line_thread_args = {
      request, request_line, request_line_len};

  pthread_create(&request_line_thread, NULL, __request_parse_request_line,
                 &request_line_thread_args);

  const char *header_field_start = request_str + index;
  u64 header_field_length = 0;
  pthread_t header_field_thread;
  struct __request_header_field_arguments header_field_thread_arg = {
      header_field_start, &header_field_length, size - index};

  // pthread_create(&header_field_thread, NULL,
  // __request_read_http_header_block,
  //                &header_field_thread_arg);

  request->headers = read_http_header_block(header_field_start,
                                            &header_field_length, size - index);
  index += header_field_length;
  __request_read_request_body(request, request_str, index, size);

  return result;
}

void request_destroy(Request *request) {
  clean_uri(request->uri);
  free(request->body);
  clear_http_headers(request->headers);
  free(request);
}

void request_result_add_error(Request_Result *result, REQUEST_ERROR err) {
  result->err = result->err | 1 << err;
}

void request_result_remove_error(Request_Result *result, REQUEST_ERROR err) {
  result->err = result->err & ~(1 << err);
}

int8_t request_result_check_error(Request_Result *result, REQUEST_ERROR err) {
  return (result->err & 1 << err) == err;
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

REQUEST_ERROR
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

REQUEST_ERROR
__request_check_request_uri(struct Request *request, char *uri, size_t size) {

  FILE *file = fopen(uri, "r");

  if (!file)

    return -1;

  return REQUEST_LINE_URI_IS_VALID;
}

u64 __request__read_line(char *str) {
  u64 i = 0;
  while (i < HTTP_HEADER_FIELD_MAX_LENGTH && str[i] != '\n') {
    (i)++;
  }
  if (i >= HTTP_HEADER_FIELD_MAX_LENGTH) {
    return -1;
  }
  return i;
}

void skip_spaces(const char *str, size_t size, size_t *start) {
  while ((str[*start] == ' ' || str[*start] == '\t') && *start < size) {
    (*start)++;
  }
}

void *__request_parse_request_line(void *arg) {

  struct __request_thread_arguments *args =
      (struct __request_thread_arguments *)arg;

  const char *start = args->start;
  size_t size = args->length;
  REQUEST_ERROR *err = malloc(sizeof(REQUEST_ERROR));

  if (size > REQUEST_BODY_MAX_LENGTH) {
    perror("the request's request line is too long!\n");
    *err = REQUEST_LINE_TOO_LONG;
    return err;
  }

  size_t i = 0;
  char *method = (char *)calloc(1, METHOD_MAX_LENGTH);
  size_t method_len = METHOD_MAX_LENGTH;
  char *uri = (char *)calloc(1, URI_MAX_LENGTH);
  size_t uri_len = URI_MAX_LENGTH;

  skip_spaces(start, size, &i);
  while (start[i] != ' ' && i < METHOD_MAX_LENGTH) {
    method[i] = start[i];
    i++;
  }

  method_len = strlen(method);
  if (method_len > METHOD_MAX_LENGTH) {
    perror("method is too long\n");
    *err = REQUEST_LINE_METHOD_TOO_LONG;
    return err;
  }

  int method_state =
      __request_get_request_method(args->request, method, method_len);

  switch (method_state) {
  case UNSUPPORTED_METHOD_CHARACTER:
    perror("unsupported method character\n");
    break;
  case LOWER_CASE_METHOD_CHARACTER:
    perror("lower case character in method\n");
    break;
  }

  skip_spaces(start, size, &i);

  size_t j = 0;

  while (start[i + j] != ' ' && j < URI_MAX_LENGTH) {
    uri[j] = start[i + j];
    j++;
  }
  if (j >= URI_MAX_LENGTH) {
    perror("couldn't read uri! uri too long\n");
    *err = REQUEST_LINE_URI_TOO_LONG;
    return err;
  }
  i += j;
  uri_len = strlen(uri);

  __request_check_request_uri(args->request, uri, uri_len);
  URI uri_;
  uri_.uri.str = uri;
  uri_.uri.len = uri_len;
  uri = NULL;
  args->request->uri = uri_;

  char http_version_s[HTTP_VERSION_MAX_LENGTH];

  if (sscanf(start, "%8s", http_version_s) < 1) {
    perror("couldn't read http version from request \n");
    *err = -1;
    return err;
  }
  if (strncmp(http_version_s, "HTTP/", 5) != 0) {
    perror("");
    *err = -1;
    return err;
  }
  if (http_version_s[5] < '0' || http_version_s[5] > '9' ||
      http_version_s[7] < '0' || http_version_s[7] > '9' ||
      http_version_s[6] != '.') {
    fprintf(stderr, "version invalid! http version: %s is invalid",
            http_version_s);
    *err = REQUEST_LINE_HTTP_VERSION_IS_INVALID;
    return err;
  }

  float ver = http_version_s[5] - '0' + 0.1 * (http_version_s[7] - '0');

  args->request->http_version = ver;

  printf("%d %.*s %f \n", args->request->method,
         (int)args->request->uri.uri.len, args->request->uri.uri.str,
         args->request->http_version);

  free(method);

  *err = 0;
  return err;
}

int8_t __request_check_http_version_support(float http_vers) {
  if (http_vers == 0.9f || http_vers == 1.0f)
    return DEPRECATED_HTTP_VERSION;
  if (http_vers == 1.1f || http_vers == 3.0f || http_vers == 3.0f)
    return SUPPORTED_HTTP_VERSION;
  return UNSUPPORTED_HTTP_VERSION;
}

void __request_read_request_header_field(struct Request *request, char *start,
                                         size_t size) {
  if (!request || !start || size <= 0) {
    return;
  }

  char field[100];
  short field_len = 0;
  char *value = calloc(1, 3000);
  size_t value_len = 0;
  memset(field, 0, 100);
  for (; field_len < size && start[field_len] != ':'; field_len++) {
    switch (start[field_len]) {
    case '\'':
      break;
    case '\"':
      break;
    case '\\':
      break;
    default:
      field[field_len] = start[field_len];
      break;
    }
  }
  size_t i = 0;
  skip_spaces(start + field_len + 1, size, &i);
  for (; i + value_len < size && start[i + value_len] != ' '; value_len++) {
    value[value_len] = start[i + value_len];
  }
}

void __request_read_request_body(Request *request, const char *str_request,
                                 size_t start, size_t size) {
  char *body = calloc(1, REQUEST_BODY_MAX_LENGTH);
  for (size_t i = 0; i + start < size; i++) {
    switch (str_request[i + start]) {
    case '<':
      body[i] = '&';
      i++;
      body[i] = '&';
      i++;
      body[i] = 'l';
      i++;
      body[i] = 't';
      break;
    case '>':
      body[i] = '&';
      i++;
      body[i] = '&';
      i++;
      body[i] = 'g';
      i++;
      body[i] = 't';
      break;
    default:
      body[i] = str_request[i + start];
      break;
    }
  }
}

void *__request_read_http_header_block(void *arg) {
  return (void *)read_http_header_block(
      ((struct __request_header_field_arguments *)arg)->header_field_start,
      ((struct __request_header_field_arguments *)arg)->header_field_length,
      ((struct __request_header_field_arguments *)arg)
          ->header_fields_max_length);
}
