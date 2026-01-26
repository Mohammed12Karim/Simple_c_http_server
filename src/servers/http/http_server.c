#include "http_server.h"
#include "../server.h"
#include "request.h"
#include "response.h"
#include <stdlib.h>

/*
 * Private Declarations:
 */

void *launch_http_server(Server *server);

Response_Result *uri_handler_not_found(URI uri);
Response_Result *handle_get_request(Server *server, Request *request);
Response_Result *handle_post_request(Server *server, Request *request);
Response_Result *handle_head_request(Server *server, Request *request);
Response_Result *handle_put_request(Server *server, Request *request);
Response_Result *handle_patch_request(Server *server, Request *request);
Response_Result *handle_delete_request(Server *server, Request *request);
Response_Result *handle_connect_request(Server *server, Request *request);
Response_Result *handle_options_request(Server *server, Request *request);
Response_Result *handle_trace_request(Server *server, Request *request);
Response_Result *handle_unsupported_request(Server *server, Request *request);
Response_Result *handle_undefined_request(Server *server, Request *request);
Response_Result *handle_result_err(Request_Result *result);

void handle_unspported_http_version(Server *server, Request *request);

/*
 * Public Definitions:
 */

Http_Server *create_http_server() {
  Http_Server *server = calloc(1, sizeof(Server));
  server->server = server_constructor(AF_INET, SOCK_STREAM, 0, INADDR_ANY, 4456,
                                      50, launch_http_server);
  return server;
}

int8_t server_transfer_all_server_uri(struct Http_Server *dest,
                                      struct Http_Server *src) {
  if (!dest || !src) {
    return -1;
  }
  if (src->server_uri.head == NULL) {
    return -1;
  }
  dest->server_uri.head = src->server_uri.head;
  src->server_uri.head = NULL;
  return 0;
}

REQUEST_HANDLER uri_get_url_handler(struct Http_Server *server, URI *uri,
                                    struct URI_MAP_ATTR *attr) {
  if (!server || !server->server_uri.head) {
    return NULL;
  }

  struct uri_node *node = server->server_uri.head;

  while (!node && compare_uri(node->uri, uri) != 0) {
    node = node->next;
  }
  if (!node) {
    return NULL;
  }

  if (node->attr->method != attr->method) {
    return NULL;
  }

  if (compare_regex(node->attr->regex, attr->regex) != 0) {
    return NULL;
  }

  return node->handler;
}

int8_t uri_set_url_handler(struct Http_Server *server, URI *uri,
                           Response_Result *(*fp)(struct Request *request),
                           struct URI_MAP_ATTR *attr) {
  if (!server || server->server_uri.head == NULL) {
    return -1;
  }

  struct uri_node *node = server->server_uri.head, *pnode = NULL;

  while (!node && compare_uri(node->uri, uri) != 0) {
    pnode = node;
    node = node->next;
  }
  if (node) {
    return 1;
  }

  struct uri_node *new_node = calloc(1, sizeof(struct uri_node));
  new_node->uri = uri;
  new_node->handler = fp;
  new_node->attr = attr;
  new_node->next = NULL;
  pnode->next = new_node;

  return 0;
}

Response_Result *handle_request(struct Http_Server *server,
                                Request_Result *result) {

  if (result->err != 0) {
    handle_result_err(result);
  }

  Request *request = result->request;

  if (request->http_version < 1.1f) {
  }

  switch (request->method) {
  case GET_METHOD:
    return handle_get_request(server, request);
    break;
  case HEAD_METHOD:
    return handle_head_request(server, request);
    break;
  case POST_METHOD:
    return handle_post_request(server, request);
    break;
  case PUT_METHOD:
    return handle_put_request(server, request);
    break;
  case PATCH_METHOD:
    return handle_patch_request(server, request);
    break;
  case DELETE_METHOD:
    return handle_delete_request(server, request);
    break;
  case CONNECT_METHOD:
    return handle_connect_request(server, request);
    break;
  case OPTIONS_METHOD:
    return handle_options_request(server, request);
    break;
  case TRACE_METHOD:
    return handle_trace_request(server, request);
    break;
  case UNDEFINED_METHOD:
    return handle_undefined_request(server, request);
    break;
  case UNSUPPORTED_METHOD:
    return handle_unsupported_request(server, request);
    break;
  default:
    return NULL;
    break;
  }
}

/*
 * Private Definitions:
 */

Response_Result *handle_get_request(Server *server, Request *request) {
  if (!server || !server || !request || !request->body) {
    return NULL;
  }
  struct URI_MAP_ATTR *attr = malloc(sizeof(struct URI_MAP_ATTR));
  attr->method = GET_METHOD;
  attr->regex.str = NULL;
  attr->regex.len = 0;

  REQUEST_HANDLER handler;

  handler = uri_get_url_handler(server, &request->uri, attr);

  if (!handler) {
    uri_handler_not_found(request->uri);
  }

  Response_Result *res = handler(request);

  return 0;
}
Response_Result *handle_post_request(Server *server, Request *request) {
  if (!server || !server || !request || !request->body) {
    return NULL;
  }
  struct URI_MAP_ATTR *attr = malloc(sizeof(struct URI_MAP_ATTR));
  attr->method = POST_METHOD;
  attr->regex.str = NULL;
  attr->regex.len = 0;

  REQUEST_HANDLER handler;

  handler = uri_get_url_handler(server, &request->uri, attr);

  if (!handler) {
    uri_handler_not_found(request->uri);
  }

  Response_Result *res = handler(request);

  return 0;
}
Response_Result *handle_head_request(Server *server, Request *request) {
  if (!server || !request || !request->body) {
    return NULL;
  }
  struct URI_MAP_ATTR *attr = malloc(sizeof(struct URI_MAP_ATTR));
  attr->method = HEAD_METHOD;
  attr->regex.str = NULL;
  attr->regex.len = 0;

  REQUEST_HANDLER handler;

  handler = uri_get_url_handler(server, &request->uri, attr);

  if (!handler) {
    uri_handler_not_found(request->uri);
  }

  Response_Result *res = handler(request);

  return 0;
}
Response_Result *handle_put_request(Server *server, Request *request) {
  if (!server || !request || !request->body) {
    return NULL;
  }
  struct URI_MAP_ATTR *attr = malloc(sizeof(struct URI_MAP_ATTR));
  attr->method = PUT_METHOD;
  attr->regex.str = NULL;
  attr->regex.len = 0;

  REQUEST_HANDLER handler;

  handler = uri_get_url_handler(server, &request->uri, attr);

  if (!handler) {
    uri_handler_not_found(request->uri);
  }

  Response_Result *res = handler(request);

  return 0;
}
Response_Result *handle_patch_request(Server *server, Request *request) {
  if (!server || !request || !request->body) {
    return NULL;
  }
  struct URI_MAP_ATTR *attr = malloc(sizeof(struct URI_MAP_ATTR));
  attr->method = PATCH_METHOD;
  attr->regex.str = NULL;
  attr->regex.len = 0;

  REQUEST_HANDLER handler;

  handler = uri_get_url_handler(server, &request->uri, attr);

  if (!handler) {
    uri_handler_not_found(request->uri);
  }

  Response_Result *res = handler(request);

  return 0;
}
Response_Result *handle_delete_request(Server *server, Request *request) {
  if (!server || !request || !request->body) {
    return NULL;
  }
  struct URI_MAP_ATTR *attr = malloc(sizeof(struct URI_MAP_ATTR));
  attr->method = DELETE_METHOD;
  attr->regex.str = NULL;
  attr->regex.len = 0;

  REQUEST_HANDLER handler;

  handler = uri_get_url_handler(server, &request->uri, attr);

  if (!handler) {
    uri_handler_not_found(request->uri);
  }

  Response_Result *res = handler(request);

  return 0;
}
Response_Result *handle_connect_request(Server *server, Request *request) {
  if (!server || !request || !request->body) {
    return NULL;
  }
  struct URI_MAP_ATTR *attr = malloc(sizeof(struct URI_MAP_ATTR));
  attr->method = CONNECT_METHOD;
  attr->regex.str = NULL;
  attr->regex.len = 0;

  REQUEST_HANDLER handler;

  handler = uri_get_url_handler(server, &request->uri, attr);

  if (!handler) {
    uri_handler_not_found(request->uri);
  }

  Response_Result *res = handler(request);

  return 0;
}
Response_Result *handle_options_request(Server *server, Request *request) {
  if (!server || !request || !request->body) {
    return NULL;
  }
  struct URI_MAP_ATTR *attr = malloc(sizeof(struct URI_MAP_ATTR));
  attr->method = OPTIONS_METHOD;
  attr->regex.str = NULL;
  attr->regex.len = 0;

  REQUEST_HANDLER handler;

  handler = uri_get_url_handler(server, &request->uri, attr);

  if (!handler) {
    uri_handler_not_found(request->uri);
  }

  Response_Result *res = handler(request);

  return 0;
}
Response_Result *handle_trace_request(Server *server, Request *request) {
  if (!server || !request || !request->body) {
    return NULL;
  }
  struct URI_MAP_ATTR *attr = malloc(sizeof(struct URI_MAP_ATTR));
  attr->method = TRACE_METHOD;
  attr->regex.str = NULL;
  attr->regex.len = 0;

  REQUEST_HANDLER handler;

  handler = uri_get_url_handler(server, &request->uri, attr);

  if (!handler) {
    uri_handler_not_found(request->uri);
  }

  Response_Result *res = handler(request);

  return 0;
}
Response_Result *handle_unsupported_request(Server *server, Request *request) {
  if (!server || !request || !request->body) {
    return NULL;
  }

  // struct URI_MAP_ATTR *attr = malloc(sizeof(struct URI_MAP_ATTR));
  // attr->method = GET_METHOD;
  // attr->regex.str = NULL;
  // attr->regex.len = 0;

  REQUEST_HANDLER handler;

  // handler = uri_get_url_handler(server, &request->uri, attr);

  if (!handler) {
    uri_handler_not_found(request->uri);
  }

  Response_Result *res = handler(request);

  return 0;
}
Response_Result *handle_undefined_request(Server *server, Request *request) {
  if (!server || !request || !request->body) {
    return NULL;
  }

  // struct URI_MAP_ATTR *attr = malloc(sizeof(struct URI_MAP_ATTR));
  // attr->method = UNDEFINED_METHOD;
  // attr->regex.str = NULL;
  // attr->regex.len = 0;

  REQUEST_HANDLER handler;

  // handler = uri_get_url_handler(server, &request->uri, attr);

  if (!handler) {
    uri_handler_not_found(request->uri);
  }

  Response_Result *res = handler(request);

  return 0;
}

Response_Result *handle_result_err(Request_Result *result) { return NULL; }

void *launch_http_server(Server *server) {}
