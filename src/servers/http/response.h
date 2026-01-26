#ifndef SERVER_RESPONSE_H
#define SERVER_RESPONSE_H

#include "../../defaults.h"
#include "http_methods.h"

#define RESPONSE_MAX_SIZE Mib(20)

#define RESPONSE_DEFAULT_SIZE Mib(5)

typedef struct Response {

  char status[10];
  HTTP_METHODS method;

  int status_number;
  char *host;
} Response;

typedef struct {
  int err;
  Response *response;
} Response_Result;

struct Response *response_create(int http_version, int status_code,
                                 char *reason_phrase);

string response_to_string(struct Response *response);

#endif // !SERVER_RESPONSE_H
