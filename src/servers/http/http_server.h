#ifndef SERVER_SERVERS_HTTP_SERVER_H
#define SERVER_SERVERS_HTTP_SERVER_H

#include "../server.h"
#include "request.h"
#include "response.h"

struct URI_MAP_ATTR {
  HTTP_METHODS method;
  string regex;
};

struct uri_node {
  URI *uri;
  struct uri_node *next;
  struct URI_MAP_ATTR *attr;
  Response_Result *(*handler)(struct Request *request);
};

struct URI_list {
  struct uri_node *head;
};

typedef struct Http_Server {
  Server server;
  struct URI_list server_uri;
} Http_Server;

Http_Server *create_http_server();
void destroy_http_server(struct Http_Server *server);

/*
 * handle the request generated from request_construct
 * @param
 * result: Response_Result the result
 * request
 */
Response_Result *handle_request(Http_Server *server, Request_Result *request);

/*
 * map a handler for uri in a server with specifics attributes like methods
 */
int8_t uri_set_url_handler(struct Http_Server *server, URI *uri,
                           Response_Result *(*fp)(struct Request *request),
                           struct URI_MAP_ATTR *attr);
// void *(*uri_get_uri_func(URI *url))(struct Request *request);

/*
 * get the handler set to the uri with matched attributes
 * @return
 * handler or NULL if not found
 * @param
 * server: Server on which the uri is saved
 * uri: the uri to find
 * attr: uri attributes like method etc...
 */
REQUEST_HANDLER uri_get_url_handler(struct Http_Server *server, URI *uri,
                                    struct URI_MAP_ATTR *attr);

int8_t server_transfer_server_uri(struct Http_Server *dest,
                                  struct Http_Server *src, URI *uri);
int8_t server_transfer_all_server_uri(struct Http_Server *dest,
                                      struct Http_Server *src);

#endif // !server_server_http_server_h
