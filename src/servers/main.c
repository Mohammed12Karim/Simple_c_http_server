#include "http_server.h"
#include "server_list.h"

int main() {

  add_server(create_http_server(), HTTP_SERVER);
  lanch_list_server();

  return 0;
}
