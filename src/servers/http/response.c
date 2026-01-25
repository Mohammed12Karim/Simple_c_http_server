#include "response.h"
#include <stdio.h>
#include <stdlib.h>

u8 check_response(struct Response *response);
// u8 check_response_request_line(struct Response* response);
// u8 check_response(struct Response* response);
// u8 check_response(struct Response* response);

string response_to_string(struct Response *response) {
  string str;
  str.str = (char *)malloc(RESPONSE_DEFAULT_SIZE);
  snprintf(str.str, str.len, "%d %3d %.10s", response->method,
           response->status_number, response->status);

  return str;
}
