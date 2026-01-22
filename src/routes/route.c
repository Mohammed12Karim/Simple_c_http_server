#include "route.h"

/*
 * Private Declarations:
 */

/*
 * Public Declarations:
 */

void set_route(string route,struct URI_MAP_ATTR* attr, struct Response(*(*func)(int, ...))) ;

// Response *get_route(string route, struct URI_MAP_ATTR *attr) {
//   Server *server = get_server(HTTP_SERVER);
//    REQUEST_HANDLER handler = uri_get_url_handler(server, (URI *)&route, attr);
// 	if (!handler) {
//
// 	}
//
// 	// Response* response = handlerp();
// };

/*
 * Private Definitions:
 */
