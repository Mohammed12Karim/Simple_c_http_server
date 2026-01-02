#ifndef SERVER_REQUEST_H
#define SERVER_REQUEST_H

#include "../defaults.h"
#include "http_methods.h"

typedef enum {

  UNSUPPORTED_METHOD_CHARACTER = -2,
  LOWER_CASE_METHOD_CHARACTER = -1,

  URI_NOT_FOUND,
  INVALID_ACCESS_TO_URI,

  REQUEST_LINE_IS_VALID = 1,
  REQUEST_LINE_METHOD_IS_VALID,
  REQUEST_LINE_URI_IS_VALID,
  REQUEST_LINE_HTTP_VERSION_IS_VALID,

} REQUEST_LINE_ERROR;

struct Request {
  int error;
  HTTP_METHODS method;
  float http_version;
  char *uri, *host, *body, *user_agent, *accept_type, *accept_language,
      *accept_enc, *connection_type, *upgrade_insecure_request, *sec_fetch_mode,
      *sec_fetch_dest, *sec_fetch_site, *sec_fetch_user, *priority;
};

struct Request *request_construct(char *str_request);
struct Request *request_handle(char *str_request);

void handle_request(struct Request *request);

string request_to_string(struct Request *request);

#endif
