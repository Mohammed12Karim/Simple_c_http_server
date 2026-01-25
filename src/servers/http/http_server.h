#ifndef SERVER_SERVER_HTTP_SERVER_H
#define SERVER_SERVER_HTTP_SERVER_H

#include "request.h"
#include "response.h"
#include "server.h"

Server* create_http_server();

Response_Result* handle_request(Server *server, Request_Result *result);


/*
 * map a uri to a handler for a server with arguments
 */
int8_t uri_set_url_handler(struct Server *server, URI *uri,
                           Response_Result *(*fp)(struct Request *request),
                           struct URI_MAP_ATTR *attr);
// void *(*uri_get_uri_func(URI *url))(struct Request *request);

/*
 *
 */
REQUEST_HANDLER uri_get_url_handler(struct Server *server, URI *uri,
                                    struct URI_MAP_ATTR *attr);



#endif // !server_server_http_server_h
