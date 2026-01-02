#ifndef SERVER_ROUTES_ROUTE_H
#define SERVER_ROUTES_ROUTE_H


#include <stddef.h>

void set_route(char* route, size_t size, struct Response(* func(int x,...)));

#endif
