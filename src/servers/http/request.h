#ifndef SERVER_REQUEST_H
#define SERVER_REQUEST_H

#include "../../defaults.h"
#include "http_headers.h"
#include "http_methods.h"
#include "response.h"
#include "uri_.h"
#include <stddef.h>
#include <stdint.h>

typedef enum {
  REQUEST_LINE_TOO_LONG = 1,

  REQUEST_LINE_METHOD_TOO_LONG,
  REQUEST_LINE_URI_TOO_LONG,

  REQUEST_LINE_HTTP_VERSION_IS_INVALID,

  UNSUPPORTED_METHOD_CHARACTER,
  LOWER_CASE_METHOD_CHARACTER,

  URI_NOT_FOUND,
  INVALID_ACCESS_TO_URI,

  REQUEST_LINE_IS_VALID,
  REQUEST_LINE_METHOD_IS_VALID,
  REQUEST_LINE_URI_IS_VALID,
  REQUEST_LINE_HTTP_VERSION_IS_VALID,

  REQUEST_HEADER_TOO_LONG,
  REQUEST_HEADER_FIELD_TOO_LONG,

} REQUEST_ERROR;

typedef struct Request {
  HTTP_METHODS method;
  float http_version;
  URI uri;
  char *body;
  struct http_headers *headers;
} Request;

typedef struct Request_Result {
  int err;
  Request *request;
} Request_Result;

struct Request_Result *request_construct(const char *request_str,
                                         const size_t size);
void request_destroy(Request *request);

typedef Response_Result *(*REQUEST_HANDLER)(struct Request *request);

string request_to_string(Request *request);

void request_result_add_error(Request_Result *result, REQUEST_ERROR err);
void request_result_remove_error(Request_Result *result, REQUEST_ERROR err);
int8_t request_result_check_error(Request_Result *result, REQUEST_ERROR err);

#endif
