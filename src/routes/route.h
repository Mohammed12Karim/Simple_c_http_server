#ifndef SERVER_ROUTES_ROUTE_H
#define SERVER_ROUTES_ROUTE_H

#include "../defaults.h"
#include "../server/response.h"
#include "../server/server_list.h"

#include <stddef.h>

typedef Response_Result *(*HANDLE_REQUEST)(struct Request *request);

void set_route(string route,struct URI_MAP_ATTR* attr, struct Response(*(*func)(int, ...))) ;
Response *get_route(string route, struct URI_MAP_ATTR* attr);

#endif
