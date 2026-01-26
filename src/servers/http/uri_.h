#ifndef SERVER_SERVER_URI_H
#define SERVER_SERVER_URI_H

#include "../../defaults.h"
#include "../../structures/binary_tree.h"
#include "http_methods.h"
#include <stddef.h>
#include <stdint.h>

typedef struct URI {
  string uri;
  IBinary_tree *path_variable;
} URI;

void clean_uri(URI);

int8_t uri_check(URI *uri);

int8_t compare_uri(URI *uri1, URI *uri2);

#endif // !SERVER_SERVER_URI_H
